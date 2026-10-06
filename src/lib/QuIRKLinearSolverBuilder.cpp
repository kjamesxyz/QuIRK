#include "QuIRKLinearSolverBuilder.hpp"
#include "PlayaLinearSolverBuilder.hpp"

#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

namespace py = pybind11;
using namespace Playa;

LinearSolver<double> QuIRKLinearSolverBuilder::createQuIRKSolver(const py::object& quirkSolver) {

    // Grab solver name
    std::string name = quirkSolver.attr("name").cast<std::string>();
    Out::root() << "        Name extracted" << std::endl;
    
    // This is the file name that QuIRK generates
    std::string solver_file_name = Teuchos::toString(name) + "-solver.xml";
    Out::root() << "        File name declared" << std::endl;

    // Write out the parameter list from QuIRK
    quirkSolver.attr("write_parameter_list")(); 
    Out::root() << "        write_parameter_list called" << std::endl;

    // Load in the file
    std::ifstream file(solver_file_name); 
    Out::root() << "        found solver_file" << std::endl;
    
    // Return
    return LinearSolverBuilder::createSolver(solver_file_name);

    
    // std::string name = quirkSolver.attr("name").cast<std::string>();
    // quirkSolver.attr("get_parameter_list")().cast<ParameterList>();

    // std::string file_name = Teuchos::toString(name) + "-solver.xml";
    // std::ifstream file(file_name);
    // return LinearSolverBuilder::createSolver(file_name);
}
