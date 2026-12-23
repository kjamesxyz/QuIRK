#pragma once 

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "PlayaLinearOperatorDecl.hpp"

namespace py = pybind11;
using LinOp = Playa::LinearOperator<double>; 
using Vec = Playa::Vector<double>;

namespace quirk {
    py::array_t<double> vectorToNumpy(const Vec& v);
    py::array_t<double> linOpToNumpy(const LinOp& A);
    Vec vectorFromNumpy(const py::array& v);
    LinOp linOpFromQuIRK(const py::object& obj);
}
