#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/QuirkyNumpy.hpp"

namespace py = pybind11;
using DoubleArr = py::array_t<double, py::array::c_style | py::array::forcecast>;

// Binding to turn a Playa object into a NumPy object.
void bind_to_numpy(py::module_& m) {
    m.def(
        "to_numpy",
        &quirk::vectorToNumpy,
        py::arg("v")
    )
    .def(
        "to_numpy",
        &quirk::linOpToNumpy,
        py::arg("A")
    );
}

// Binding to turn a NumPy object into a Playa object.
void bind_from_numpy(py::module_& m) {
    m.def(
        "from_numpy",
        [](DoubleArr nparray) -> py::object {
            if (nparray.ndim() == 1) {
                return py::cast(quirk::vectorFromNumpy(nparray));
            }
            if (nparray.ndim() == 2) {
                return py::cast(quirk::linOpFromQuIRK(nparray));
            }
            throw py::value_error("from_numpy() expects a 1-D, 2-D array, or quirk.LinearOperator");
        },
        py::arg("array")
    );
}
