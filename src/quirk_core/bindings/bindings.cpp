#include <pybind11/pybind11.h>
#include "Sundance.hpp"
// #include "test_rcp.hpp"
// #include "bindPlayaLinearSolver.hpp"

namespace py = pybind11;

void bind_PlayaPreconditioner(py::module_&);



PYBIND11_MODULE(quirk_core, m){
    bind_PlayaPreconditioner(m);
}
