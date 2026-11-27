#include <pybind11/pybind11.h>

#include "py_preconditioner.hpp"

namespace py = pybind11;

void bind_QuirkyPreconditioners(py::module_& m){
    m.def(
        "wrap_precond_factory",
        py::overload_cast<const std::string, const py::dict>(&quirk::wrapQuirkyPreconditionerFactory),
        py::arg("name"), py::arg("params"),
        "Wraps a QuIRK Preconditioner factory into a Playa PreconditionerFactory."
    );
}
