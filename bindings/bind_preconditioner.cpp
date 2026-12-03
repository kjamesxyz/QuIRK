#include <pybind11/pybind11.h>

#include "quirk/tramp_apply.hpp"
#include "quirk/tramp_preconditioner.hpp"

namespace py = pybind11;

void bind_QuirkyPreconditioners(py::module_& m){
    m.def(
        "wrap_precond",
        &quirk::getOp,
        py::arg("qlop"), py::arg("domain"), py::arg("range"), py::arg("method"),
        "Warps a QuIRK preconditioner as a Playa LinearOperator"
    )
    .def(
        "wrap_preconditioner_factory",
        py::overload_cast<const std::string&, const py::dict&>(&quirk::getPreconditionerFactory),
        py::arg("name"), py::arg("params"),
        "Wraps a QuIRK PreconditionerFactory as a Playa PreconditionerFactory"
    )
    .def(
        "wrap_preconditioner_factory",
        py::overload_cast<const std::string&>(&quirk::getPreconditionerFactory),
        py::arg("name"),
        "Wraps a QuIRK PreconditionerFactory as a Playa PreconditionerFactory"
    );
}
