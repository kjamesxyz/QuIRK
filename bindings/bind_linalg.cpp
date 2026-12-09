#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "quirk/tramp_linalg.hpp"

namespace py = pybind11;

// void bind_LinearOperator(py::module_& m){
//     py::class_<quirk::QuirkyLinearOperator>(m, "LinearOperator")
//     .def(
//         py::init<Playa::LinearOperator<double>>()
//     )
//     .def(
//         "__add__",
//         &quirk::QuirkyLinearOperator::add,
//         py::is_operator()
//     )
//     .def_property_readonly(
//         "rows",
//         &quirk::QuirkyLinearOperator::rows
//     )
//     .def_property_readonly(
//         "cols",
//         &quirk::QuirkyLinearOperator::cols
//     )
//     .def(
//         "apply",
//         &quirk::QuirkyLinearOperator::apply,
//         py::arg("vec")
//     );
// }
// using qlop = quirk::QuirkyLinearOperator;

// void bind_QuirkyLinearOperator(py::module_& m){
//     py::class_<qlop>(m, "LinearOperator")
//     .def(
//         py::init<Playa::LinearOperator<double>>()
//     )
//     .def(
//         "__add__",
//         &qlop::add,
//         py::is_operator()
//     )
//     .def_property_readonly(
//         "row", 
//         &qlop::rows
//     )
//     .def_property_readonly(
//         "cols",
//         &qlop::cols
//     )
//     .def(
//         "apply",
//         &qlop::apply,
//         py::arg("x")
//     );
// }
