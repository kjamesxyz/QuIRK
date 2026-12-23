#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

#include "quirk/QuIRKLinearSolverBuilder.hpp"
#include "PlayaLinearSolverBuilder.hpp"
#include "Teuchos_ParameterList.hpp"

namespace py = pybind11;

Playa::LinearSolver<double> QuirkyLinearSolverBuilder::createSolver(const std::string& name, const Playa::PreconditionerFactory<double>& precFac){
    Teuchos::ParameterList params;

    // params.set("")

}
