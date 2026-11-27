#include <pybind11/pybind11.h>

#include "py_operations.hpp"
#include "py_preconditioner.hpp"

namespace py = pybind11;

void bind_QuirkyPreconditioners(py::module_& m){
    m.def(
        "wrap_precond",
        &quirk::wrapQuirkyLinearOperator,
        py::arg("qlop"), py::arg("domain"), py::arg("range"), py::arg("method"),
        "Warps a QuIRK preconditioner as a Playa LinearOperator"
    );
}
