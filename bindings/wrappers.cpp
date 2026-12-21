#include <pybind11/pybind11.h>

#include "quirk/QuirkyLinearOperator.hpp"

namespace py = pybind11;


void wrap_Quirk(py::module_& m){
    m.def(
        "wrap_linop",
        &quirk::getLinearOperator, 
        py::arg("qlop"), py::arg("domain"), py::arg("range"),
        "Helper to wrap a QuIRK LinearOperator as a _LinearOperator (Playa::LinearOperator<double>)"
    )
    .def(
        "wrap_preconditioner",
        &quirk::getLinearOperator, 
        py::arg("qlop"), py::arg("domain"), py::arg("range"),
        "Helper to wrap a QuIRK LinearOperator as a _LinearOperator (Playa::LinearOperator<double>)"
    );
}


