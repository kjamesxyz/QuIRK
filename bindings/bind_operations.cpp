#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "Epetra_Vector.h"
#include "PlayaEpetraMatrix.hpp"
#include "PlayaEpetraMatrixOps.hpp"
#include "PlayaEpetraVector.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"

namespace py = pybind11;
using Vector = Playa::Vector<double>;
using LinOp = Playa::LinearOperator<double>;
using EpMat = Playa::EpetraMatrix;

namespace {
    const Epetra_CrsMatrix& stored_matrix(const LinOp& op){
            const auto* wrapper = dynamic_cast<const EpMat*>(op.ptr().get());
            if (wrapper == nullptr){
                throw py::type_error("This operator has no stored Epetra matrix to read.");
            }
            return *wrapper ->crsMatrix();
        }
} // end namespace anonymous

void bind_read_in(py::module_& m){
    m.def(
        "read_in",
        [](const LinOp& op){
            const Epetra_CrsMatrix& A = stored_matrix(op);

            int* row_start = nullptr; 
            int* columns = nullptr;
            double* values = nullptr; 

            if (A.ExtractCrsDataPointers(row_start, columns, values) != 0){
                throw py::value_error("Matrix storage is not finalized.");
            }

            py::capsule owner(new LinOp(op), [](void* p) { delete static_cast<LinOp*>(p); });

            py::array_t<int> indptr(A.NumMyRows() + 1, row_start, owner); // View of row starts
            py::array_t<int> indices(A.NumMyNonzeros(), columns, owner); // View of column numbers
            py::array_t<double> data(A.NumMyNonzeros(), values, owner); // View of the values

            indptr.attr("setflags")(py::arg("write") = false);
            indices.attr("setflags")(py::arg("write") = false);
            data.attr("setflags")(py::arg("write") = false);

            py::object py_A = py::module_::import("scipy.sparse").attr("csr_matrix");
            return py_A(py::make_tuple(data,indices,indptr), py::arg("shape") = py::make_tuple(A.NumMyRows(), A.NumMyCols()), py::arg("copy") = false);
        }, 
        py::arg("op"),
        "Read-only scipy CST view of a stored matrix."
    );
}

void bind_operations(py::module_& m){
    m.def(
        "diagonal",
        [](const LinOp& A){
            TEUCHOS_TEST_FOR_EXCEPTION(
                A.ptr().is_null(), 
                std::runtime_error, 
                "quirk.pyplaya.diagonal(): Operator handle is empty."
            );

            TEUCHOS_TEST_FOR_EXCEPTION(
                Teuchos::rcp_dynamic_cast<const EpMat>(A.ptr()).is_null(),
                std::runtime_error,
                "quirk.pyplaya.diagonal(): Need an Epetra matrix (not a matrix-free linear operator nor block matrix)."
            );

            Vector rtn = Playa::getEpetraDiagonal(A);
        },
        py::arg("A"),
        "Extracts diagonal elements from a Playa::LinearOperator<double>"
    )
    .def(
        "reciprocal",
        [](const Vector& v){
            Vector rtn = v.copy();
            Epetra_Vector& raw_rtn = Playa::EpetraVector::getConcrete(rtn);
            int err = raw_rtn.Reciprocal(raw_rtn);
            TEUCHOS_TEST_FOR_EXCEPTION(err != 0, std::runtime_error, "reciprocal() found a zero entry.");
            return rtn;
        }
    );
}
