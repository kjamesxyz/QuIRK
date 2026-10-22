// registers Playa objects 
#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaSimpleAddedOpDecl.hpp"

namespace py = pybind11;

// Bind LinearOperator to quirk._quirk._PlayaLinearOperator
void bind_Playa_LinearOperator(py::module_& m){
    py::class_<Playa::LinearOperator<double>>(m, "_PlayaLinearOperator")
        .def(py::init<>())
        .def("domain", &Playa::LinearOperator<double>::domain)
        .def("range", &Playa::LinearOperator<double>::range)
        .def("apply", &Playa::LinearOperator<double>::apply)
        .def("apply_transpose", &Playa::LinearOperator<double>::applyTranspose);
}

void bind_Playa_operations(py::module_& m){
    m.def("add_plops",
        [](const Playa::LinearOperator<double>& A, const Playa::LinearOperator<double>& B) {
            Teuchos::Array<Playa::LinearOperator<double>> ops = Teuchos::tuple(A,B);
            return Playa::addedOperator(ops);
        }
    );
}
