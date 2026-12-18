// single entry point for all bindings
#include <pybind11/pybind11.h>
// #include "Sundance.hpp"

namespace py = pybind11;

/* Each binding to be included in quirk_core module */
void bind_Playa_LinearOperator(py::module_&);
void bind_Playa_Matrix(py::module_&);
void bind_Playa_VectorSpace(py::module_&);
void bind_Playa_Vector(py::module_&);

// void bind_LinearOperator(py::module_&);
void bind_PyApply(py::module_&);
void bind_QuirkyPreconditioners(py::module_&);

void bind_Playa_operations(py::module_&);
void bind_Playa_operators(py::module_&);

void bind_matrix(py::module_&);
void bind_diagonal(py::module_&);

void bind_testing(py::module_&);

PYBIND11_MODULE(_quirk, m){
    /* Make a new module (referenced by m) and do all of these things */
    bind_Playa_Matrix(m);
    bind_Playa_LinearOperator(m);
    bind_Playa_VectorSpace(m);
    bind_Playa_Vector(m);

    // bind_LinearOperator(m);
    bind_PyApply(m);
    bind_QuirkyPreconditioners(m);
    
    bind_Playa_operations(m);
    bind_Playa_operators(m);

    bind_matrix(m);
    bind_diagonal(m);

    bind_testing(m);
    
    // bind_Sundance_LinearProblem(m);
}
