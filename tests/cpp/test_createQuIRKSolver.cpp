#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

#include "Sundance.hpp"
#include "QuIRKLinearSolverBuilder.hpp"

namespace py = pybind11;
using namespace Sundance;

int main(int argc, char** argv){
    /* Build LinearSolver from QuIRK */
    // Keeps python interpreter going as long as "guard" is alive
    py::scoped_interpreter guard{}; 

    

    try {
        // Try a well-built package first
        py::module_ np = py::module_::import("numpy"); 
        Out::root() << "Numpy imported successfully" << std::endl;

        // Import quirk
        py::module_ quirk = py::module_::import("quirk");
        Out::root() << "quirk imported successfully" << std::endl;

        // Import quirk.linalg as qla
        py::module_ qla = py::module_::import("quirk.linalg");
        Out::root() << "quirk.linalg imported successfully" << std::endl;

        // Build a SundanceFGMRESSolver() from quirk
        py::object pyFGMRESSolver = qla.attr("SundanceFGMRESSolver")();
        Out::root() << "pyFGMRESSolver constructed successfully" << std::endl;
        

        // Create the Solver from a QuIRK object
        LinearSolver<double> qSolver = QuIRKLinearSolverBuilder::createQuIRKSolver(pyFGMRESSolver);
        Out::root() << "qSolver constructed successfully" << std::endl;


    } catch (py::error_already_set &e) {
        Out::root() << "Python error: " << e.what() << std::endl;
    }

    
}
