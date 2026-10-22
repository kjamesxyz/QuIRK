// Example 2D heat equation problem. 
#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

#include "Sundance.hpp"

namespace py = pybind11;
using namespace Sundance;

int main(int argc, char** argv){
    py::scoped_interpreter guard{};
}
