#include <pybind11/pybind11.h>
#include "bindTeuchos_RCP.hpp"
#include "test_rcp.hpp"

namespace py = pybind11;

void bind_RCPLifecycleFixture(py::module_& m){
    py::class_<RCPLifecycleFixture, Teuchos::RCP<RCPLifecycleFixture>>(m, "RCPLifecycleFixture")
        .def(py::init<>())
        .def_readwrite("value", &RCPLifecycleFixture::value);

    m.def("make_fixture", &make_fixture);
    m.def("get_live_count", []() {return RCPLifecycleFixture::live_count;});
}
