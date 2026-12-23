#include <pybind11/pybind11.h>

#include "PlayaDenseSerialMatrix.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaSimpleIdentityOpDecl.hpp"
#include "PlayaVectorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace py = pybind11;
using Vec = Playa::Vector<double>;
using VecSpc = Playa::VectorSpace<double>;
using LinOp = Playa::LinearOperator<double>;


void bind_Playa_VectorSpace(py::module_& m){
    py::class_<VecSpc>(m, "_VectorSpace")
    .def(
        "create_member",
        [](const VecSpc& space){
            return space.createMember();
        }
    )
    .def(
        "dim",
        [](const VecSpc& space){
            return space.dim();
        }
    );
}

void bind_Playa_Vector(py::module_& m){
    py::class_<Vec>(m, "_Vector")
    .def(py::init<>())
    .def(
        "accept_copy_of",
        [](Vec& v, Vec other){
            v.acceptCopyOf(other);
        },
        py::arg("other"),
        "Exposes Playa::Vector's acceptCopyOf() member function."
    )
    .def(
        "copy",
        [](const Vec& v){
            return v.copy();
        },
        "Exposes Playa::Vector's copy() member function."
    )
    .def(
        "norm2",
        [](const Vec& v){
            return v.norm2();
        },
        "Exposes Playa::Vector's norm2() member function."
    )
    .def(
        "randomize",
        [](Vec& v){
            return v.randomize();
        },
        "Exposes Playa::Vector's randomize() member function."
    )
    .def(
        "set_to_constant",
        [](Vec& v, double c){
            v.setToConstant(c);
        },
        py::arg("c"),
        "Exposes Playa::Vector's setToConstant(c) member function."
    )
    .def(
        "zeros_like",
        [](const Vec& v){
            return v.zeros_like();
        },
        "Exposes Playa::Vector's zeros_like() member function."
    );
}


void bind_Playa_LinearOperator(py::module_& m){
    py::class_<LinOp>(m, "_LinearOperator")
    .def(py::init<>())
    .def(
        "_apply",
        [](const LinOp& A, const Vec& x, Vec& out) {
            if (x.dim() != A.domain().dim())
                throw py::value_error("Input dimension does not match operator domain.");
            if (out.dim() != A.range().dim())
                throw py::value_error("Output dimension does not match operator range.");
            A.apply(x,out);
        },
        py::arg("in"), py::arg("out"),
        py::call_guard<py::gil_scoped_release>()
    )
    .def(
        "apply",
        [](const LinOp& A, const Vec& x) {
            Vec out = A.range().createMember();
            A.apply(x,out);
            return out;
        },
        py::arg("x"),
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
        [](const VecSpc& space){
            return Playa::identityOperator<double>(space);
        },
        py::arg("space")
    );
}
