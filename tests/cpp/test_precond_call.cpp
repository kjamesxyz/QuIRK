#include <pybind11/pybind11.h>
#include "Sundance.hpp"

namespace py = pybind11;

int main(int argc, char** argv){
    try{
        Out::root() << "We made it." << std::endl;
    }
    catch (std::exception& e) {
        Sundance::handleException(e);
    }
}
