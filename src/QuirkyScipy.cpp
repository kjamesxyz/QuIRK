#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/QuirkyScipy.hpp"

#include "Epetra_Comm.h"
#include "PlayaEpetraVector.hpp"
#include "PlayaEpetraMatrix.hpp"
#include "PlayaLinearOperatorImpl.hpp"
#include "PlayaVectorImpl.hpp"

namespace py = pybind11;
using Vector = Playa::Vector<double>;
using LinOp = Playa::LinearOperator<double>;

namespace quirk {

    namespace {
        // Returns stored matrix
        static const Epetra_CrsMatrix* storedMatrix(const LinOp& A) {
            auto* m = dynamic_cast<const Playa::EpetraMatrix*>(A.ptr().get());
            return m ? m -> crsMatrix() : nullptr;
        }

        // Enforce serial
        static void requireSerial(const Epetra_Comm& comm){
            if (comm.NumProc() != 1) throw std::runtime_error("to_numpy/to_csr can only support 1 process.");
        }
    } // end anonymous namespace

    // Public-facing function for converting Playa::LinearOperator<double> to scipy.sparse.csr_matrix
    __attribute__((visibility("default")))
    py::tuple linOpToScipyCsr(const LinOp& A){
        // Initialize return
        const Epetra_CrsMatrix* M = storedMatrix(A);
        
        // AT THIS TIME, ONLY LINOPS WITH STORED MATRICES ARE SUPPORTED. (MATRIX-FREE OPS ARE UNSUPPORTED).
        if (!M) throw std::runtime_error("to_csr needs a stored Epetra matrix.");

        // Require serial
        requireSerial(M->Comm());

        // Initizialize pointers, indices, and data
        py::array_t<int> indptr(M->NumMyRows() + 1);
        py::array_t<int> indices(M->NumMyNonzeros());
        py::array_t<double> data(M->NumMyNonzeros());

        // Pointers for each of the above.
        int* rp = indptr.mutable_data();
        int* cp = indices.mutable_data();
        double* dp = data.mutable_data();

        // Build the output
        int pos = 0;
        for (int i = 0; i < M->NumMyRows(); ++i) {
            int n = 0;
            int* inds = nullptr;
            double* vals = nullptr;

            // Ensure intput matrix was finalized.
            if (M->ExtractMyRowView(i, n, vals, inds) != 0)
                throw std::runtime_error("Could not read a matrix row. Was it finalized?");
            
            // Fill in matrix row-by-row
            rp[i] = pos;
            std::copy_n(vals, n, dp + pos);
            for (int j = 0; j < n; ++ j) {
                cp[pos + j] = M->ColMap().GID(inds[j]);
            }

            pos += n;
        }

        rp[M->NumMyRows()] = pos;
        return py::make_tuple(data, indices, indptr, py::make_tuple(A.range().dim(), A.domain().dim()));
    }

} // end quirk namespace 
