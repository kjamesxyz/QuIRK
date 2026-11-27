#pragma once 

#include <pybind11/pybind11.h>

#include "PlayaPreconditionerFactory.hpp"

namespace py = pybind11;

namespace quirk {
    // Playa::LinearOperator<double> wrap
    Playa::PreconditionerFactory<double> wrapQuirkyPreconditionerFactory(const std::string& name, const py::dict& params);
    Playa::PreconditionerFactory<double> wrapQuirkyPreconditionerFactory(const std::string& name);
}
