// single entry point for all bindings
#include <pybind11/pybind11.h>
#include "Sundance.hpp"

namespace py = pybind11;

/* Each binding to be included in quirk_core module */
void bind_Playa_LinearOperator(py::module_&);
void bind_Playa_operations(py::module_&);

PYBIND11_MODULE(_quirk, m){
    /* Make a new module (referenced by m) and do all of these things */
    bind_Playa_LinearOperator(m);
    bind_Playa_operations(m);
    
    // bind_Sundance_LinearProblem(m);
}
