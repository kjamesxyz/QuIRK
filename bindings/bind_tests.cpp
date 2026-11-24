// helper for testing
#include <pybind11/pybind11.h>
#include "Sundance.hpp"

namespace py = pybind11;

void bind_testing(py::module_& m){
    py::module_ t = m.def_submodule("_testing", "Testing helpers.");
    t.def(
        "make_space", 
        [](const int& n) -> Playa::VectorSpace<double>{
            static Playa::VectorType<double> vecType = new Playa::EpetraVectorType();
            return vecType.createEvenlyPartitionedSpace(Playa::MPIComm::self(), n);
        },
        py::arg("n"),
        "Create a vector space of length n"
    );
}
