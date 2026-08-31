#include <pybind11/pybind11.h>
#include "PlayaGenericLeftPreconditioner.hpp"
#include "trampolinePlayaGenericLeftPreconditioner.hpp"

namespace py = pybind11;
using namespace Playa;

template <class Scalar>
void bind_PlayaGenericLeftPreconditioner(py::module_& m, const char* name){
    using Playa::LinearOperator;
    using Playa::LinearSolver; 
    using Playa::GenericLeftPreconditioner; 
    using Playa::PreconditionerFactory;
    using Playa::Vector; 
    using Playa::SolverState; 

    py::class_<GenericLeftPreconditioner<Scalar>, Teuchos::RCP<GenericLeftPreconditioner<Scalar>>>(m, name)
        // ctor
        .def(py::init<const LinearOperator<Scalar>&>())

        // member functions
        .def("get_op", &GenericLeftPreconditioner<Scalar>::left,
            "Returns the LinearOperator for the preconditioner.");
}
