#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"

namespace py = pybind11;

void bind_PlayaLinearOperator(py::module_& m){
    py::class_<Playa::Vector>(m, "Vector");

    py::class_<Playa::LinearOperator>(m, "LinearOperator")
        .def("apply")
}
