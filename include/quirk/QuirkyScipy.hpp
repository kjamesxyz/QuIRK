/*
    Header for QuirkyScipy.hpp

    WARNING: NOT CURRENTLY FULLY SUPPORTED
*/

#pragma once 

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "PlayaLinearOperatorDecl.hpp"

namespace py = pybind11;
using LinOp = Playa::LinearOperator<double>; 

namespace quirk {

    // Converts a Playa::LinearOperator into a scipy.sparse.csr_matrix
    py::tuple linOpToScipyCsr(const LinOp& A);

} // end namespace quirk
