#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/QuirkyNumpy.hpp"

#include "Epetra_Comm.h"
#include "PlayaEpetraVector.hpp"
#include "PlayaEpetraVectorType.hpp"
#include "PlayaEpetraVectorSpace.hpp"
#include "PlayaEpetraMatrix.hpp"
#include "PlayaLinearOperatorImpl.hpp"
#include "PlayaVectorImpl.hpp"

namespace py = pybind11;
using DoubleArr = py::array_t<double, py::array::c_style | py::array::forcecast>;
using IntArr = py::array_t<int, py::array::c_style | py::array::forcecast>;
using LinOp = Playa::LinearOperator<double>;
using Vec = Playa::Vector<double>;
using VecSpc = Playa::VectorSpace<double>;

namespace quirk {

    namespace {
        // Returns stored matrix
        static const Epetra_CrsMatrix* storedMatrix(const LinOp& A) {
            auto* m = dynamic_cast<const Playa::EpetraMatrix*>(A.ptr().get());
            return m ? m -> crsMatrix() : nullptr;
        }

        // Enforce serial
        static void requireSerial(const Epetra_Comm& comm){
            if (comm.NumProc() != 1) throw std::runtime_error("to_numpy/to_scipy can only support 1 process.");
        }

        // Reject matrices too large
        static int toInt(py::ssize_t n) {
            if (n > std::numeric_limits<int>::max()) throw py::value_error("Array is too large to be converted.");
            return static_cast<int>(n);
        }

        // Makes a vector space of size n
        static Playa::VectorSpace<double> makeSpace(int n){
            if (Playa::MPIComm::world().getNProc() != 1)
                throw std::runtime_error("to_playa can only support 1 process.");
            Playa::VectorType<double> vecType(new Playa::EpetraVectorType());
            return vecType.createEvenlyPartitionedSpace(Playa::MPIComm::world(), n);
        }

        // Fetches the Epetra map inside of a space
        static const Epetra_Map& mapOf(const VecSpc& space){
            auto* es = dynamic_cast<const Playa::EpetraVectorSpace*>(space.ptr().get());
            if (!es) throw std::runtime_error("Expected an Epetra vector space.");
            return *es->epetraMap();
        }


        // Helper method to turn a numpy matrix/array into a Playa::LinearOperator<double>
        static LinOp matrixFromNumpy(int nRows, int nCols, const int* ptr, const int* ind, const double* data){
            VecSpc range = makeSpace(nRows);
            VecSpc domain = makeSpace(nCols);
            std::vector<int> counts(nRows); 
            for (int i = 0; i < nRows; ++i){
                counts[i] = ptr[i+1] - ptr[i];
            }
            auto M = Teuchos::rcp(new Epetra_CrsMatrix(Copy, mapOf(range), counts.data(), true));
            for (int i = 0; i < nRows; ++i){
                if (counts[i] == 0) continue; 
                if (M->InsertGlobalValues(i, counts[i], data + ptr[i], ind + ptr[i]) < 0)
                    throw std::runtime_error("Matrix insertion failed.");
            }
            if (M->FillComplete(mapOf(domain),mapOf(range)) != 0)
                throw std::runtime_error("Matrix finalization failed.");

            Teuchos::RCP<Playa::LinearOperatorBase<double>> base = Teuchos::rcp(new Playa::EpetraMatrix(M, domain, range));
            return LinOp(base);

        }


    } // end namespace anonymous

    // Translate a Playa::Vector<double> to ndarray
    __attribute__((visibility("default")))
    py::array_t<double> vectorToNumpy(const Vec& v){
        const Epetra_Vector& ev = Playa::EpetraVector::getConcrete(v);
        requireSerial(ev.Comm());
        py::array_t<double> out(ev.MyLength()); // Allocate the numpy array
        std::copy_n(ev.Values(), ev.MyLength(), out.mutable_data());
        return out;
    }

    // Translate a numpy vector into a Playa::Vector<double>
    __attribute__((visibility("default")))
    Vec vectorFromNumpy(const py::array& v) {
        if (v.attr("dtype").attr("kind").cast<std::string>() == "c")
            throw py::type_error("Complex numbers are not currently supported.");
        DoubleArr a = DoubleArr::ensure(v);
        if (a.ndim() != 1) throw py::value_error("A vector needs a 1-D numpy array.");
        Vec rtn = makeSpace(toInt(a.size())).createMember();
        std::copy_n(a.data(), a.size(), Playa::EpetraVector::getConcrete(rtn).Values());
        return rtn;
    }

    // Translate a Playa::LinearOperator<double> to ndarray
    __attribute__((visibility("default")))
    py::array_t<double> linOpToNumpy(const LinOp& A){
        const py::ssize_t nRows = A.range().dim();
        const py::ssize_t nCols = A.domain().dim();

        py::array_t<double> out({nRows,nCols});
        std::fill_n(out.mutable_data(), out.size(), 0.0);
        auto d = out.mutable_unchecked<2>();

        if (const Epetra_CrsMatrix* M = storedMatrix(A)) { // Read entried directly if possible
            requireSerial(M->Comm());
            for (int i = 0; i < M->NumMyRows(); ++i){
                int n = 0;
                int* inds = nullptr;
                double* vals = nullptr;

                if (M -> ExtractMyRowView(i, n, vals, inds) != 0)
                    throw std::runtime_error("Could not read a matrix row. Was it finalized?");
                
                const int row = M -> RowMap().GID(i);
                for (int k = 0; k < n; ++k){
                    d(row, M -> ColMap().GID(inds[k])) = vals[k];
                }
            }
        } else { // Otherwise, we need to get them manually
            Vec x = A.domain().createMember();
            Vec y = A.range().createMember();

            x.zero();
            // Strategy: Apply the operator to e_j one at a time.
            for (py::ssize_t j = 0; j < nCols; ++j) {
                x[j] = 1.0;
                A.apply(x,y);
                const Epetra_Vector& ey = Playa::EpetraVector::getConcrete(y);
                requireSerial(ey.Comm());
                for (py::ssize_t i = 0; i < nRows; ++i){
                    x[j] = 0.0;
                }
            }
        }

        return out;
    }




    // Translate a quirk.LinearOperator into a Playa::LinearOperator<double>
    __attribute__((visibility("default")))
    LinOp linOpFromQuIRK(const py::object& obj){
        if (py::isinstance<py::array>(obj)){ // If it is a dense numpy array
            if (obj.attr("dtype").attr("kind").cast<std::string>() == "c") // If complex input
                throw py::type_error("Complex numbers are not currently supported.");

            DoubleArr a = DoubleArr::ensure(obj);
            if (!a) throw py::type_error("Array must be numeric."); 
            if (a.ndim() != 2) throw py::value_error("An operator must be a 2-D numpy array.");

            const int nRows = toInt(a.shape(0));
            const int nCols = toInt(a.shape(1));
            std::vector<int> ind, ptr{0};
            std::vector<double> data;
            ptr.reserve(static_cast<size_t>(nRows) + 1);
            auto d = a.unchecked<2>();
            for (int i = 0; i < nRows; ++i) {
                for (int j = 0; j < nCols; ++j){
                    if (d(i,j) != 0.0) {data.push_back(d(i,j)); ind.push_back(j);}
                    
                }
                ptr.push_back(toInt(data.size()));
            }

            return matrixFromNumpy(nRows, nCols, ptr.data(), ind.data(), data.data());

        }

        if (!py::hasattr(obj, "tocsr")) throw py::type_error("Expected a numpy array of scipy sparse matrix.");
        py::object csr = obj.attr("tocsr")();
        if (csr.attr("dtype").attr("kind").cast<std::string>() == "c")
            throw py::type_error("Complex numbers are not currently supported.");

        const auto shape = csr.attr("shape").cast<std::pair<py::ssize_t, py::ssize_t>>();
        const int rows = toInt(shape.first);
        const int cols = toInt(shape.second);
        toInt(csr.attr("nnz").cast<py::ssize_t>());

        IntArr ptrs = csr.attr("indptr").cast<IntArr>();
        IntArr inds = csr.attr("indices").cast<IntArr>();
        DoubleArr data = csr.attr("data").cast<DoubleArr>();
        return matrixFromNumpy(rows, cols, ptrs.data(), inds.data(), data.data());
        
    }

}// end namespace quirk


