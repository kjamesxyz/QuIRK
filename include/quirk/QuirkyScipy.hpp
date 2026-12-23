#pragma once 

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "PlayaLinearOperatorDecl.hpp"

namespace py = pybind11;
using LinOp = Playa::LinearOperator<double>; 

namespace quirk {
    py::tuple linOpToScipyCsr(const LinOp& A);
}
