// helper for testing
#include <pybind11/pybind11.h>

namespace py = pybind11;

void bind_testing(py::module_& m){
    py::module_ t = m.def_submodule("_testing", "Testing helpers.");
    t.def(
        "make_space", 
        [](const int& n) {return new Playa::VectorSpace(n)}
    );
}
