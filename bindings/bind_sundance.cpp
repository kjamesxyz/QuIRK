#include <pybind11/pybind11.h>

#include "SundanceLinearProblem.hpp"

namespace py = pybind11;
namespace sun = Sundance;

// Bind Sundance::LinearProblem to QuIRK::SundanceLinearProblem
void bind_Sundance_LinearProblem(py::module_& m){
    py::class_<sun::LinearProblem>(m,"SundanceLinearProblem");
    // I am not sure if I need any of the original functionality here.
}
