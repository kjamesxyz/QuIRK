#include <pybind11/pybind11.h>

namespace py = pybind11;

void bind_Playa_Vector(py::module_&);

PYBIND11_MODULE(pyplaya, m){
    bind_Playa_Vector(m);
}
