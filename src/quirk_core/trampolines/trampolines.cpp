#include <pybind11/pybind11.h>
#include "Sundance.hpp"

namespace py = pybind11;

void tramp_dummy(py::module_&);

PYBIND11_MODULE(quirk_trampolines, m){
    tramp_dummy(m);
}
