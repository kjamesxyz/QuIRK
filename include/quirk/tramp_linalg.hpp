#pragma once 

#include <pybind11/numpy.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaSimpleAddedOpDecl.hpp"
#include "PlayaSimpleAddedOpImpl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace py = pybind11;

namespace quirk {
    Playa::LinearOperator<double> buildFromPythonLinearOperator(pybind11::object obj,
                                                                const Playa::VectorSpace<double>& domain,
                                                                const Playa::VectorSpace<double>& range,
                                                                const std::string& method = "apply");
} // end namespace quirk
