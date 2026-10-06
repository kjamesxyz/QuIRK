#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

#include "Sundance.hpp"

namespace py = pybind11;
using namespace Sundance;

int main(int argc, char** argv){
    /* Build LinearSolver from a QuIRK-generated parameter list */
    try{
        // Grab file
        std::ifstream file("quirk-fgmres.xml");
        
        // Build solver
        LinearSolver<double> solver = LinearSolverBuilder::createSolver("quirk-fgmres.xml"); 
    }
    catch (std::exception& e) {
        Sundance::handleException(e);
    }




}
