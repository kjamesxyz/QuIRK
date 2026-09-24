#include <pybind11/pybind11.h>
#include "Sundance.hpp"

namespace py = pybind11;
using namespace Sundance;

int main(int argc, char** argv){
    try{
        
        // Now I see. I need to do the full solver architecture.
        std::ifstream file("tests/cpp/quirk-fgmres.xml");
        LinearSolver<double> solver = LinearSolverBuilder::createSolver("quirk-fgmres.xml"); 

    }
    catch (std::exception& e) {
        Sundance::handleException(e);
    }
}
