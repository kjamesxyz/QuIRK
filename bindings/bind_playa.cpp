// registers Playa objects 
#include <pybind11/pybind11.h>

#include "PlayaDenseSerialMatrix.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaSimpleAddedOpDecl.hpp"
#include "PlayaSimpleIdentityOpDecl.hpp"
#include "PlayaSimpleIdentityOpImpl.hpp"
#include "Teuchos_Array.hpp"
#include "Teuchos_RCP.hpp"
#include "Teuchos_Describable.hpp"

namespace py = pybind11;

// Bind LinearOperator to quirk._quirk._PlayaLinearOperator
void bind_Playa_LinearOperator(py::module_& m){
    py::class_<Playa::LinearOperator<double>>(m, "_PlayaLinearOperator")
        .def(
            "domain",
            [](const Playa::LinearOperator<double>& A){
                return A.domain();
            }
        )
        .def(
            "range",
            [](const Playa::LinearOperator<double>& A){
                return A.range();
            }
        )
        .def(
            "apply_into",
            [](const Playa::LinearOperator<double>& A, const Playa::Vector<double>& x, Playa::Vector<double>& y){
                return A.apply(x,y);
            },
            py::arg("x"), py::arg("y"),
            py::call_guard<py::gil_scoped_release>()
        )
        .def(
            "apply",
            [](const Playa::LinearOperator<double>& A, const Playa::Vector<double>& x){
                Playa::Vector<double> rtn = A.range().createMember();
                A.apply(x,rtn);
                return rtn;
            },
            py::arg("x"),
            py::call_guard<py::gil_scoped_release>()
        )
        .def_property_readonly(
            "shape",
            [](const Playa::LinearOperator<double>& A){
                return py::make_tuple(A.domain().dim(), A.range().dim());
            }
        )
        .def(
            "matrix",
            [](Playa::LinearOperator<double>& A){
                return A.matrix();
            }
        );
}

void bind_Playa_Matrix(py::module_& m){
    py::class_<Playa::DenseSerialMatrix>(m, "_PlayaDenseSerialMatrix")
        .def(
            py::init<const Playa::VectorSpace<double>&, const Playa::VectorSpace<double>&>()
        )
        .def(
            "apply",
            [](const Playa::DenseSerialMatrix& A, const Playa::Vector<double>& in, Playa::Vector<double> out){
                Teuchos::ETransp transApplyType;
                return A.apply(transApplyType, in, out);
            },
            py::arg("in"), py::arg("out")
        );
}

// Binding VectorSpace to quirk._quirk._PlayaVectorSpace
void bind_Playa_VectorSpace(py::module_& m){
    py::class_<Playa::VectorSpace<double>>(m, "_PlayaVectorSpace")
        .def("dim", 
            [](const Playa::VectorSpace<double>& s){
                return s.dim();
            }, "Length of vectors in this space.")
        .def("create_member",
            [](const Playa::VectorSpace<double>& s){
                return s.createMember();
            }, "Create a new vector in this space.");
}

// Binding Vector to quirk._quirk._PlayaVector
void bind_Playa_Vector(py::module_& m){
    py::class_<Playa::Vector<double>>(m, "_PlayaVector")
        .def(
            "randomize",
            [](Playa::Vector<double>& v) {v.randomize();}, 
            "Generate a random vector"
        )
        .def(
            "fill_with_constant",
            [](Playa::Vector<double>& v, double c) { v.setToConstant(c);}, 
            py::arg("value"),
            "Overrides all entries in vector with value.")
        .def(
            "copy",
            [](const Playa::Vector<double>& v){return v.copy();},
            "Creates a deep copy of v."
        )
        .def(
            "update",
            [](Playa::Vector<double>& v, double alpha, const Playa::Vector<double>& x, double gamma){
                return v.update(alpha, x, gamma);
            },
            py::arg("alpha"), py::arg("x"), py::arg("gamma")
        )
        .def(
            "norm2", 
            [](const Playa::Vector<double>& v) {
                return v.norm2();
            }
        )
        .def(
            "space",
            [](const Playa::Vector<double>& v){
                return v.space();
            }
        );

}


void bind_Playa_operations(py::module_& m){
    m.def("add_plops",
        [](const Playa::LinearOperator<double>& A, const Playa::LinearOperator<double>& B) {
            Teuchos::Array<Playa::LinearOperator<double>> ops = Teuchos::tuple(A,B);
            return Playa::addedOperator(ops);
        }
    );
}


void bind_Playa_operators(py::module_& m){
    m.def(
        "build_Playa_identity", 
        [](const Playa::VectorSpace<double>& vecSpace){
            return Playa::identityOperator<double>(vecSpace);
        },
        py::arg("space"),
        "Builds an identity operator given a vector space."
    );
}
