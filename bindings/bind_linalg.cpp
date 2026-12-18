#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace py = pybind11;
using Vector = Playa::Vector<double>;

// Gives python access to Playa::Vectors via quirk.playa.vector
void bind_Playa_Vector(py::module_& m){
    py::class_<Vector>(m, "_Vector")
    .def(
        "copy",
        [](const Vector& v){
            return v.copy();
        },
        "Exposes Playa::Vector's copy() member function."
    )
    .def(
        "norm2",
        [](const Vector& v){
            return v.norm2();
        },
        "Exposes Playa::Vector's norm2() member function."
    )
    .def(
        "randomize",
        [](Vector& v){
            return v.randomize();
        },
        "Exposes Playa::Vector's randomize() member function."
    )
    .def(
        "set_to_constant",
        [](Vector& v, double c){
            v.setToConstant(c);
        },
        py::arg("c"),
        "Exposes Playa::Vector's setToConstant(c) member function."
    )
    .def(
        "zeros_like",
        [](const Vector& v){
            return v.zeros_like();
        },
        "Exposes Playa::Vector's zeros_like() member function."
    );
}
