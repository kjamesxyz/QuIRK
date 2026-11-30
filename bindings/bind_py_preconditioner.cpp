#include <pybind11/pybind11.h>

#include "py_operations.hpp"
#include "py_preconditioner.hpp"

namespace py = pybind11;

void bind_QuirkyPreconditioners(py::module_& m){
    m.def(
        "wrap_precond",
        &quirk::wrapQuirkyLinearOperator,
        py::arg("qlop"), py::arg("domain"), py::arg("range"), py::arg("method"),
        "Warps a QuIRK preconditioner as a Playa LinearOperator"
    )
    .def(
        "wrap_preconditioner_factory",
        py::overload_cast<const std::string&, const py::dict&>(&quirk::wrapQuirkyPreconditionerFactory),
        py::arg("name"), py::arg("params"),
        "Wraps a QuIRK PreconditionerFactory as a Playa PreconditionerFactory"
    )
    .def(
        "wrap_preconditioner_factory",
        py::overload_cast<const std::string&>(&quirk::wrapQuirkyPreconditionerFactory),
        py::arg("name"),
        "Wraps a QuIRK PreconditionerFactory as a Playa PreconditionerFactory"
    );
}
