#include <pybind11/pybind11.h>
#include "Sundance.hpp"
#include "../../../tests/cpp/test_rcp.hpp"

namespace py = pybind11;

//completed
void bind_SundanceLinearProblem(py::module_&);

//tests
void bind_RCPLifecycleFixture(py::module_&);

PYBIND11_MODULE(quirk_core, m){
    //completed
    bind_SundanceLinearProblem(m);
    
    //tests
    bind_RCPLifecycleFixture(m);
}
