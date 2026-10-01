#include "QuIRKLinearSolverBuilder.hpp"
#include "PlayaLinearSolverBuilder.hpp"

#include <pybind11/pybind11.h>

namespace py = pybind11;

using Playa::LinearSolverBuilder;
using Playa::LinearSolver;
using Teuchos::ParameterList; 

// LinearSolver<double> QuirkyLinearSolverBuilder::createSolver(const py::object& quirkSolver) {
//     ParameterList params = quirkSolver.attr("get_parameter_list")().cast<Teuchos::ParameterList>();
//     return Playa::LinearSolverBuilder::createSolver(params);
// }

// LinearSolver<double> LinearSolverBuilder::createQuIRKSolver(const py::object& quirkSolver) {
//     ParameterList solverParams = quirkSolver.attr("get_parameter_list")().cast<ParameterList>();
//     return Playa::LinearSolverBuilder::createSolver(solverParams);
// }

LinearSolver<double> QuIRKLinearSolverBuilder::createQuIRKSolver(const py::object& quirkSolver) {
    ParameterList solverParams = quirkSolver.attr("get_parameter_list")().cast<ParameterList>();
    return LinearSolverBuilder::createSolver(solverParams);
}
