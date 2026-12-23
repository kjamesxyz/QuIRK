#pragma once

#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

#include "PlayaDefs.hpp"
#include "PlayaLinearSolverDecl.hpp"
#include "Teuchos_XMLObject.hpp"

namespace py = pybind11;

class QuirkyLinearSolverBuilder{
    public:
        static Playa::LinearSolver<double> createSolver(const std::string& name, const Playa::PreconditionerFactory<double>& precFac);
};
