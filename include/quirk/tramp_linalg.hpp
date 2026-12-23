#pragma once 

#include <pybind11/numpy.h>

#include "PlayaVectorDecl.hpp"

namespace py = pybind11;

namespace quirk {
    Playa::Vector<double> reciprocal(const Playa::Vector<double>& v);
} // end namespace quirk
