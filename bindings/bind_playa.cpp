#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaSimpleIdentityOpDecl.hpp"
#include "PlayaVectorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace py = pybind11;
using Vector = Playa::Vector<double>;
using VectorSpace = Playa::VectorSpace<double>;
using LinOp = Playa::LinearOperator<double>;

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

void bind_Playa_VectorSpace(py::module_& m){
    py::class_<VectorSpace>(m, "_VectorSpace")
    .def(
        "create_member",
        [](const VectorSpace& space){
            return space.createMember();
        }
    )
    .def(
        "dim",
        [](const VectorSpace& space){
            return space.dim();
        }
    );
}

void bind_Playa_LinearOperator(py::module_& m){
    py::class_<LinOp>(m, "_LinearOperator")
    .def(
        "apply",
        [](const LinOp& A, const Vector& in, Vector out) {
            return A.apply(in,out);
        },
        py::arg("in"), py::arg("out"),
        py::call_guard<py::gil_scoped_release>()
    )
    .def(
        "domain", 
        [](const LinOp& A){
            return A.domain();
        }
    )
    .def(
        "range",
        [](const LinOp& A){
            return A.range();
        }
    );
}

void bind_Playa_Identity(py::module_& m){
    m.def(
        "get_Playa_identity",
        [](const VectorSpace& space){
            return Playa::identityOperator<double>(space);
        },
        py::arg("space")
    );
}
