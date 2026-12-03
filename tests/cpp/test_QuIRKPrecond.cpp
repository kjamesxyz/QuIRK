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
        
        // Build identity matrix
        std::vector<std::vector<double>> identity(3, std::vector<double>(3,0.0));
        for (int i = 0; i < 3; ++i) {
            identity[i][i] = 1.0;
        }
        
        // Import quirk.linalg as qla
        py::module_ qla = py::module_::import("quirk.linalg");
        py::object qGSL = qla.attr("GaussSeidelPreconditioner")(identity);

        Out::root() << "Smoke test cleared." << std::endl;


    } catch (py::error_already_set &e) {
        Out::root() << "Python error: " << e.what() << std::endl;
    }

    
}
