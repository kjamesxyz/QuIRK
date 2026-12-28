/*
    Header for QuirkyLinearOperator.cpp
*/

#pragma once 

#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace py = pybind11;
using Plop = Playa::LinearOperator<double>;
using Pvecspc = Playa::VectorSpace<double>;

namespace quirk {
    // Converts a quirk.LinearOperator into a Playa::LinearOperator 
    Plop getLinearOperator(py::object qlop, const Pvecspc& domain, const Pvecspc& range);

} // end namespace quirk
