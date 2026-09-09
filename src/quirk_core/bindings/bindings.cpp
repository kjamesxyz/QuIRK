#include <pybind11/pybind11.h>
#include "Sundance.hpp"
// #include "test_rcp.hpp"
// #include "bindPlayaLinearSolver.hpp"

namespace py = pybind11;

//completed
// void bind_SundanceLinearProblem(py::module_&);

// template <class Scalar>
// void bind_PlayaLinearSolver(py::module_&, const char* name);

// //tests
// void bind_RCPLifecycleFixture(py::module_&);

//WIP
void bind_PlayaPreconditioner(py::module_&);


PYBIND11_MODULE(quirk_core, m){
    //completed
    // bind_SundanceLinearProblem(m);
    // bind_PlayaLinearSolver<double>(m,"LinearSolver");
    
    // //tests
    // bind_RCPLifecycleFixture(m);

    //WIP
    bind_PlayaPreconditioner(m);
}
