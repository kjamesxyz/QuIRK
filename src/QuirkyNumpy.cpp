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

        // I'm not dealing with parallel rn, so enforce serial.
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
            // Infer the domain and range
            VecSpc range = makeSpace(nRows);
            VecSpc domain = makeSpace(nCols);
            
            // Counts[i] stores the differences in indeces between row starts
            std::vector<int> counts(nRows); 
            for (int i = 0; i < nRows; ++i){
                counts[i] = ptr[i+1] - ptr[i];
            }

            // Initialize the Epetra_CrsMatrix that will store the data.
            auto M = Teuchos::rcp(new Epetra_CrsMatrix(Copy, mapOf(range), counts.data(), true));
            
            // Fill in the matrix
            for (int i = 0; i < nRows; ++i){
                // Skip empty rows
                if (counts[i] == 0) continue; 

                // Row i, column counts[i], gets data and index from ptr[i]. A negative return means there was an error.
                if (M->InsertGlobalValues(i, counts[i], data + ptr[i], ind + ptr[i]) < 0)
                    throw std::runtime_error("Matrix insertion failed.");
            }

            // Finalize the build process.
            if (M->FillComplete(mapOf(domain),mapOf(range)) != 0)
                throw std::runtime_error("Matrix finalization failed.");

            Teuchos::RCP<Playa::LinearOperatorBase<double>> base = Teuchos::rcp(new Playa::EpetraMatrix(M, domain, range));
            return LinOp(base);

        }


    } // end namespace anonymous


    // Public-facing function to convert a Playa::Vector<double> to NumPy 1-D array
    __attribute__((visibility("default")))
    py::array_t<double> vectorToNumpy(const Vec& v){
        // Grab values from input vector.
        const Epetra_Vector& ev = Playa::EpetraVector::getConcrete(v);

        // Require serial computing
        requireSerial(ev.Comm());

        // Allocate memory for NumPy array.
        py::array_t<double> out(ev.MyLength());

        // Create the numpy arrary.
        std::copy_n(ev.Values(), ev.MyLength(), out.mutable_data());

        return out;
    }

    // Public-facing function to convert a NumPy 1-D array to a Playa::Vector<double>.
    __attribute__((visibility("default")))
    Vec vectorFromNumpy(const py::array& v) {
        // Make sure the array doesn't have complex.
        if (v.attr("dtype").attr("kind").cast<std::string>() == "c")
            throw py::type_error("Complex numbers are not currently supported.");
        
        // Numpy has a lot of different ways of storing data, so this converts it to a standard layout. 
        DoubleArr a = DoubleArr::ensure(v);

        // Make sure this is a 1-D array.
        if (a.ndim() != 1) throw py::value_error("A vector needs a 1-D numpy array.");

        // Initialize an appropraite return vector.
        Vec rtn = makeSpace(toInt(a.size())).createMember();

        // Copy the values of a into return. 
        std::copy_n(a.data(), a.size(), Playa::EpetraVector::getConcrete(rtn).Values());

        return rtn;
    }

    // Public-facing function to convert a Playa::Vector<double> to NumPy 2-D array
    __attribute__((visibility("default")))
    py::array_t<double> linOpToNumpy(const LinOp& A){
        // Infer the ndarray.shape
        const py::ssize_t nRows = A.range().dim();
        const py::ssize_t nCols = A.domain().dim();
        py::array_t<double> out({nRows,nCols});

        // Initialize all values to 0.0.
        std::fill_n(out.mutable_data(), out.size(), 0.0);

        // Initialize return array.
        auto d = out.mutable_unchecked<2>();

        // If the input has a stored matrix, this process is easier.
        if (const Epetra_CrsMatrix* M = storedMatrix(A)) {
            // Require serial.
            requireSerial(M->Comm());

            // Build output
            for (int i = 0; i < M->NumMyRows(); ++i){
                int n = 0;
                int* inds = nullptr;
                double* vals = nullptr;

                // Make sure the Epetra matrix is finalized.
                if (M -> ExtractMyRowView(i, n, vals, inds) != 0)
                    throw std::runtime_error("Could not read a matrix row. Was it finalized?");
                
                // Get this row number
                const int row = M -> RowMap().GID(i);
                // Fill in entries row-by-row.
                for (int k = 0; k < n; ++k){
                    d(row, M -> ColMap().GID(inds[k])) = vals[k];
                }
            }
        } 
        // Otherwise, we will pply the operator to e_j one at a time to get its values.
        else { 
            // Initialize an input and output for the dummy applies
            Vec x = A.domain().createMember();
            Vec y = A.range().createMember();

            // Set input vector to be the zero vector.
            x.zero();
            
            for (py::ssize_t j = 0; j < nCols; ++j) {
                // Set to input to e_j.
                x[j] = 1.0;

                // Apply
                A.apply(x,y);

                // Extract values from return.
                const Epetra_Vector& ey = Playa::EpetraVector::getConcrete(y);

                // Ensure serial
                requireSerial(ey.Comm());

                // Load in values
                for (py::ssize_t i = 0; i < nRows; ++i){
                    d(i,j) = ey[i];
                }

                // Reset input
                x[j] = 0.0;
            }
        }
        return out;
    }




    // Public-facing function to convert a NumPy 2-D array to a Playa::Vector<double>.
    __attribute__((visibility("default")))
    LinOp linOpFromQuIRK(const py::object& obj){
        // If the input is dense
        if (py::isinstance<py::array>(obj)){ 
            // Make sure the ndarray isn't complex.
            if (obj.attr("dtype").attr("kind").cast<std::string>() == "c") 
                throw py::type_error("Complex numbers are not currently supported.");

            // Ensure formatting.
            DoubleArr a = DoubleArr::ensure(obj);

            // Other errors
            if (!a) throw py::type_error("Array must be numeric."); 
            if (a.ndim() != 2) throw py::value_error("An operator must be a 2-D numpy array.");

            // Infer shape
            const int nRows = toInt(a.shape(0));
            const int nCols = toInt(a.shape(1));
            
            // Initialize indices, pointers, and data
            std::vector<int> ind, ptr{0};
            std::vector<double> data;

            // Allocate memory for prt
            ptr.reserve(static_cast<size_t>(nRows) + 1);

            // Initialize return
            auto d = a.unchecked<2>();

            // Check for nonzeros and load them in
            for (int i = 0; i < nRows; ++i) {
                for (int j = 0; j < nCols; ++j){
                    if (d(i,j) != 0.0) {data.push_back(d(i,j)); ind.push_back(j);}
                    
                }
                ptr.push_back(toInt(data.size()));
            }
            return matrixFromNumpy(nRows, nCols, ptr.data(), ind.data(), data.data());
        }
        // Otherwise, we expect a sparse matrix.
        if (!py::hasattr(obj, "tocsr")) throw py::type_error("Expected a numpy array of scipy sparse matrix.");
        
        // Initialize return
        py::object csr = obj.attr("tocsr")();

        // Make sure the ndarray isn't complex.
        if (csr.attr("dtype").attr("kind").cast<std::string>() == "c")
            throw py::type_error("Complex numbers are not currently supported.");

        // Infer shape 
        const auto shape = csr.attr("shape").cast<std::pair<py::ssize_t, py::ssize_t>>();
        const int rows = toInt(shape.first);
        const int cols = toInt(shape.second);

        // Make sure array isn't too large
        toInt(csr.attr("nnz").cast<py::ssize_t>());

        // Infer pointers, indices, and data from the ndarray.
        IntArr ptrs = csr.attr("indptr").cast<IntArr>();
        IntArr inds = csr.attr("indices").cast<IntArr>();
        DoubleArr data = csr.attr("data").cast<DoubleArr>();

        // Use the infered pointers to build the return matrix. 
        return matrixFromNumpy(rows, cols, ptrs.data(), inds.data(), data.data());
        
    }

}// end namespace quirk


