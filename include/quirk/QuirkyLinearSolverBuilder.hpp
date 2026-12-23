#pragma once 

#include "PlayaLinearSolverDecl.hpp"
#include "PlayaPreconditionerFactory.hpp"

namespace py = pybind11; 

namespace quirk {
    using LinSolver = Playa::LinearSolver<double>;
    using PrecFac = Playa::PreconditionerFactory<double>;
    
    __attribute__((visibility("default")))
    LinSolver createSolver(const PrecFac& precFac, int maxIters = 500, double told = 1.0e-10, int restart = 50); 
} // end quirk namespace
