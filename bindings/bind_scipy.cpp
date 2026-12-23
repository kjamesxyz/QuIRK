#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/QuirkyScipy.hpp"

namespace py = pybind11;

void bind_to_scipy(py::module_& m) {
    m.def(
        "to_scipy",
        &quirk::linOpToScipyCsr,
        py::arg("A")
    );
}
