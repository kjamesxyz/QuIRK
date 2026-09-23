#include <pybind11/embed.h>
#include "Sundance.hpp"

namespace py = pybind11;
using namespace Sundance; 

int main(int argc, char** argv) {
    py::scoped_interpreter guard{};
    try {
        //importing python sys module
        Out::root() << "Importing python's sys package." << std::endl;
        py::module_ sys = py::module_::import("sys");
        
        //add to python's path
        Out::root() << "Adding this directory to python's path." << std::endl;
        sys.attr("path").attr("append")(".");

        //import quirk
        Out::root() << "Loading quirk" << std::endl;
        py::module_ quirk = py::module_::import("quirk");
        Out::root() << "Calling hello_quirk function." << std::endl;
        py::object hello = quirk.attr("hello_quirk")();

    }
    catch (std::exception& e) {
        Sundance::handleException(e);
    }
}
