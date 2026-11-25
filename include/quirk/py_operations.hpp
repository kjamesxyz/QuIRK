#pragma once

#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"

namespace py = pybind11;

namespace quirk{
    Playa::LinearOperator<double> buildFromQuIRK(py::object obj,
                                                const Playa::VectorSpace<double>& domain,
                                                const Playa::VectorSpace<double>& range,
                                                const std::string& method="apply");
}
