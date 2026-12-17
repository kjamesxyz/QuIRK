#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"
#include "PlayaEpetraMatrix.hpp"
#include "PlayaEpetraMatrixOps.hpp"
#include "quirk/tramp_linalg.hpp"

namespace py = pybind11;

void bind_diagonal(py::module_& m){
    m.def(
        "diagonal", 
        [](const Playa::LinearOperator<double>& A){
            TEUCHOS_TEST_FOR_EXCEPTION(A.ptr().is_null(), std::runtime_error, "diagonal(): Operator handle is empty.");
            TEUCHOS_TEST_FOR_EXCEPTION(
                Teuchos::rcp_dynamic_cast<const Playa::EpetraMatrix>(A.ptr()).is_null(),
                std::runtime_error,
                "diagonal(): Needs an Epetra matrix (not matrix-free or block.)"
            );

            Playa::Vector<double> rtn = Playa::getEpetraDiagonal(A);
            return rtn;
        },
        py::arg("A"),
        "Extracts the diagonal from a playa linearoperator."
    );
}
