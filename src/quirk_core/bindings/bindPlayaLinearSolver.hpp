#include <pybind11/pybind11.h>
#include "Sundance.hpp"

#include "PlayaLinearSolverDecl.hpp"
#include "bindTeuchos_RCP.hpp"

namespace py = pybind11;
using namespace Sundance;

template <class Scalar>
void bind_PlayaLinearSolver(py::module_& m, const char* name){
    using Playa::LinearSolver;
    using Playa::LinearOperator;
    using Playa::PreconditionerFactory;
    using Playa::Vector;
    using Playa::SolverState;

    //set the holder type
    py::class_<LinearSolver<Scalar>, Teuchos::RCP<LinearSolver<Scalar>>>(m, name)
        //default constructor
        .def(py::init<>())


        //member functions
        .def("update_tolerance", &LinearSolver<Scalar>::updateTolerance, 
             py::arg("tol"), 
             "Update the solver's convergence tolerance.")

        .def("set_user_prec", static_cast<void (LinearSolver<Scalar>::*)(
                const LinearOperator<Scalar>&,
                const LinearSolver<Scalar>&
            )>(&LinearSolver<Scalar>::setUserPrec),
            py::arg("op"), py::arg("solver"),
            "Set a user-defined preconditioner via an explicit operator and inner solver.")

        .def("set_user_prec_factory", static_cast<void (LinearSolver<Scalar>::*)(
                const PreconditionerFactory<Scalar>&
            )>(&LinearSolver<Scalar>::setUserPrec),
            py::arg("factory"),
            "Set a user-defined preconditioner via a PreconditionerFactory.") //python entry point

        .def("solve", &LinearSolver<Scalar>::solve,
            py::arg("op"), py::arg("rhs"), py::arg("soln"),
            "Solve Op * soln = rhs. Return SolverState describing convergence.")
        
        .def("name", &LinearSolver<Scalar>::name, 
            "Returns descriptive name of solver.")
        
            
        //properties
        //Python properties don't have const/non-const destinction so we bind only non-const version.
        .def_property("parameters", static_cast<Teuchos::ParameterList& (LinearSolver<Scalar>::*)()>(
                        &LinearSolver<Scalar>::parameters),
                     [](LinearSolver<Scalar>& self, const Teuchos::ParameterList& p) {
                     self.parameters() = p;
        });
}

// template void bind_PlayaLinearSolver<double>(py::module_&, const char*);
