#include <pybind11/pybind11.h>

#include "py_operations.hpp"

namespace py = pybind11;

void bind_PyApply(py::module_& m){
    m.def(
        "wrap_plop",
        &quirk::wrapQuirkyLinearOperator,
        py::arg("qlop"), py::arg("domain"), py::arg("range"), py::arg("method") = "apply",
        "Wraps a QuIRK LinearOperator as a Playa LinearOperator"
    );
}
