// single entry point for all bindings
#include <pybind11/pybind11.h>
#include "Sundance.hpp"

namespace py = pybind11;

/* Each binding to be included in quirk_core module */
void bind_Playa_LinearOperator(py::module_&);
void bind_Playa_VectorSpace(py::module_&);
void bind_Playa_Vector(py::module_&);

void bind_QuirkyLinearOperator(py::module_&);

void bind_Playa_operations(py::module_&);
void bind_Playa_operators(py::module_&);

void bind_testing(py::module_&);

PYBIND11_MODULE(_quirk, m){
    /* Make a new module (referenced by m) and do all of these things */
    bind_Playa_LinearOperator(m);
    bind_Playa_VectorSpace(m);
    bind_Playa_Vector(m);

    bind_QuirkyLinearOperator(m);
    
    bind_Playa_operations(m);
    bind_Playa_operators(m);

    bind_testing(m);
    
    // bind_Sundance_LinearProblem(m);
}
