#ifndef QUIRK_LINEAR_SOLVER_BUILDER_HPP
#define QUIRK_LINEAR_SOLVER_BUILDER_HPP

#include <pybind11/pybind11.h>

#include "PlayaDefs.hpp"
#include "PlayaLinearSolverDecl.hpp"
#include "Teuchos_XMLObject.hpp"
#include "Teuchos_ParameterList.hpp"

namespace py = pybind11;
using namespace Playa;
using namespace Teuchos; 

class QuIRKLinearSolverBuilder {
    public: 
        static LinearSolver<double> createQuIRKSolver(const py::object& quirkSolver);
};

#endif
