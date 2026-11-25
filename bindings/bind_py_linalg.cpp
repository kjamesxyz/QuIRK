#include <pybind11/pybind11.h>

#include "Sundance.hpp"
#include "py_linalg.hpp"

namespace py = pybind11;
using qlop = quirk::QuirkyLinearOperator;

void bind_QuirkyLinearOperator(py::module_& m){
    py::class_<qlop>(m, "LinearOperator")
    .def(
        py::init<Playa::LinearOperator<double>>()
    )
    .def(
        "__add__",
        &qlop::add,
        py::is_operator()
    )
    .def_property_readonly(
        "row", 
        &qlop::rows
    )
    .def_property_readonly(
        "cols",
        &qlop::cols
    )
    .def(
        "apply",
        &qlop::apply,
        py::arg("x")
    );

    m.def(
        "wrap_qlop",
        &quirk::buildFromQuIRK,
        py::arg("op"), py::arg("domain"), py::arg("range"), py::arg("method") = "apply",
        "wraps a Quirky LinearOperator as a Playa LinearOperator."
    );
}
