#include <pybind11/pybind11.h>
#include "Sundance.hpp"

namespace py = pybind11;
using namespace Sundance; 

int main(int argc, char** argv) {
    try {
        Out::root() << "Hello from Sundance!" << std::endl;
    }
    catch (std::exception& e) {
        Sundance::handleException(e);
    }
}
