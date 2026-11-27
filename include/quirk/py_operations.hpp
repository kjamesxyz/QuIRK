#pragma once

#include <pybind11/pybind11.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace py = pybind11;

namespace quirk{
    Playa::LinearOperator<double> wrapQuirkyLinearOperator(py::object qlop,
                                                const Playa::VectorSpace<double>& domain,
                                                const Playa::VectorSpace<double>& range,
                                                const std::string& method="apply");
}
