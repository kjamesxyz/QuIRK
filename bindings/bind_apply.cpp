#include <pybind11/pybind11.h>

#include "quirk/tramp_apply.hpp"

namespace py = pybind11;

void bind_PyApply(py::module_& m){
    m.def(
        "wrap_plop",
        &quirk::getOp,
        py::arg("qlop"), py::arg("domain"), py::arg("range"), py::arg("method"),
        "Wraps a QuIRK LinearOperator as a Playa LinearOperator"
    );
}
