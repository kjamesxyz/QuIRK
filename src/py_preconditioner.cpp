#include <pybind11/pybind11.h>

#include "quirk/py_preconditioner.hpp"

#include "PlayaGenericRightPreconditioner.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaPreconditionerFactory.hpp"

namespace py = bybind11;

namespace quirk {

    namespace { 

        class QuirkyPreconditionerFactory : public Playa::PreconditionerFactoryBase<double> {
            public:
                QuirkyPreconditionerFactory(std::string name, py::dict_params) : name_(std::move(name)), params_(std::move(params)) {
                    // Collect python errors
                    std::string error;
                    {
                        // Take the scope lock
                        py::gil_scoped_acquire gil;
                        try {
                            
                        }
                    }
                }
        }

    } // end namespace anonymous

} // end namespace quirk
