/*
    Header for QuirkyPreconditioner.cpp
*/

#pragma once

#include <pybind11/pybind11.h>

#include "PlayaPreconditionerFactory.hpp"

namespace py = pybind11;

namespace quirk {
    // Creates a Playa::PreconditionerFactory<double> from a name registered with quirk. Optionally accepts a python dictionary of parameters. 
    Playa::PreconditionerFactory<double> getPreconditionerFactory(const std::string& name, const py::dict& params);
    Playa::PreconditionerFactory<double> getPreconditionerFactory(const std::string& name);

} // end namespace quirk
