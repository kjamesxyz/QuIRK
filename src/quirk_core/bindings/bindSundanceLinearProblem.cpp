#include <pybind11/pybind11.h>
#include "SundanceLinearProblem.hpp

namespace py = pybdin11;
using namespace Sundance;

void bind_SundanceLinearProblem(py::module_& m){
    py::class_<LinearProblem>(m, "LinearProblem")
    .def(py::init<>())
}
