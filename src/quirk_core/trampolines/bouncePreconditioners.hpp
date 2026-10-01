#include <pybind11/pybind11.h>

#include "PlayaFGMRESSolver.hpp"

namespace py = pybdin11;
using namespace Playa;

class PyPreconditionerFactory : public PreconditionerFactoryBase<double> 
