#include <pybind11/pybind11.h>
#include "Sundance.hpp"

namespace py = pybind11;

void bind_SundanceLinearProblem(py::module_&);

PYBIND11_MODULE(quirk_core, m){
    bind_SundanceLinearProblem(m);
}
