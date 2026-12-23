#include <pybind11/pybind11.h>

#include "PlayaEpetraVectorType.hpp"
#include "PlayaMPIComm.hpp"
#include "PlayaVectorSpaceDecl.hpp"
#include "PlayaVectorType.hpp"

namespace py = pybind11;

void bind_testing_utils(py::module_& m){
    py::module_ t = m.def_submodule("_testing", "Testing helper functions.");
    t.def(
        "make_space",
        [](const int& n) -> Playa::VectorSpace<double> {
            static Playa::VectorType<double> vecType = new Playa::EpetraVectorType();
            return vecType.createEvenlyPartitionedSpace(Playa::MPIComm::self(), n);
        },
        py::arg("n"),
        "Create a vector space for vectors of length-n."
    );
}
