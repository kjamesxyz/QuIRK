#pragma once 

#include <pybind11/pybind11.h>

#include "PlayaPreconditionerFactory.hpp"

namespace quirk {
    Playa::PreconditionerFactory<double> buildFromPythonPreconditionerFactory(const std::string& name, pybind11::dict params = pybind11::dict());
}
