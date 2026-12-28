/*
    Header for QuirkyNumpy.cpp
*/

#pragma once 

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "PlayaLinearOperatorDecl.hpp"

namespace py = pybind11;
using LinOp = Playa::LinearOperator<double>; 
using Vec = Playa::Vector<double>;

namespace quirk {
    // Converts a Playa::Vector<double> into a numpy 1-D array.
    py::array_t<double> vectorToNumpy(const Vec& v);
    
    // Converts a Playa::LinearOperator<double> into a numpy 2-D array. 
    py::array_t<double> linOpToNumpy(const LinOp& A);

    // Converts a numpy 1-D array into a Playa::Vector<double>. 
    Vec vectorFromNumpy(const py::array& v);

    // Converts a numpy 2-D array into a Playa::LinearOperator<double>. 
    LinOp linOpFromQuIRK(const py::object& obj);

} // end namespace quirk
