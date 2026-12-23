#include <pybind11/pybind11.h>

namespace py = pybind11;

void bind_Playa_Vector(py::module_&);
void bind_Playa_VectorSpace(py::module_&);
void bind_Playa_LinearOperator(py::module_&);
void bind_Playa_Identity(py::module_&);

void bind_to_numpy(py::module_&);
void bind_to_scipy(py::module_&);
void bind_from_numpy(py::module_&);

// void wrap_Quirk(py::module_&);

void bind_operations(py::module_&); 
void bind_read_in(py::module_&);

void bind_testing_utils(py::module_&);

PYBIND11_MODULE(pyplaya, m){
    bind_Playa_Vector(m);
    bind_Playa_VectorSpace(m);
    bind_Playa_LinearOperator(m);
    bind_Playa_Identity(m);

    bind_to_numpy(m);
    bind_to_scipy(m);
    bind_from_numpy(m);
    // wrap_Quirk(m);

    bind_operations(m);
    bind_read_in(m);

    bind_testing_utils(m);
}
