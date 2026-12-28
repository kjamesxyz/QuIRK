/* 
    Single compilation point for quirk.pyplaya. 
    Each void function binds different functionality to quirk.pyplaya for python access.
*/

#include <pybind11/pybind11.h>

namespace py = pybind11;

// bind_playa.cpp
void bind_Playa_Vector(py::module_&);
void bind_Playa_VectorSpace(py::module_&);
void bind_Playa_LinearOperator(py::module_&);
void bind_Playa_Identity(py::module_&);

// bind_numpy.cpp
void bind_to_numpy(py::module_&);
void bind_from_numpy(py::module_&);

// bind_scipy.cpp
void bind_to_scipy(py::module_&);

// bind_operations.cpp
void bind_operations(py::module_&); 
// void bind_read_in(py::module_&);

// testing_utils.cpp
void bind_testing_utils(py::module_&);

PYBIND11_MODULE(pyplaya, m){
    bind_Playa_Vector(m);
    bind_Playa_VectorSpace(m);
    bind_Playa_LinearOperator(m);
    bind_Playa_Identity(m);

    bind_to_numpy(m);
    bind_from_numpy(m);

    bind_to_scipy(m);

    bind_operations(m);
    // bind_read_in(m);

    bind_testing_utils(m);
}
