#include <catch2/catch_session.hpp>
#include <catch2/catch_test_macros.hpp>
#include <pybind11/pybind11.h>
#include <pybind11/embed.h>
#include <pybind11/numpy.h>
#include <Teuchos_GlobalMPISession.hpp>

#include "PlayaEpetraVector.hpp"
#include "PlayaEpetraVectorType.hpp"
#include "PlayaLinearOperatorImpl.hpp"
#include "PlayaVectorImpl.hpp"
#include "PlayaVectorType.hpp"

namespace py=pybind11; 
using Vec = Playa::Vector<double>;
using LinOp = Playa::LinearOperator<double>;

// Helper for importing quirk.pyplaya
static py::module_ bindings() {
    return py::module_::import("quirk.pyplaya");
}

// Helper for making a vector of length n.
static Vec makeVector(int n) {
    Playa::VectorType<double> vecType(new Playa::EpetraVectorType());
    return vecType.createEvenlyPartitionedSpace(Playa::MPIComm::world(), n).createMember();
}

TEST_CASE("Playa::Vector<double> can be used as a numpy array.") {
    // Build a vector to test with
    Vec v = makeVector(5);
    for (int i = 0; i < 5; ++i) {
        v[i] = 2*i;
    }

    // Cross into python to call "to_numpy", then cast the result back. 
    auto a = bindings().attr("to_numpy")(v).cast<py::array_t<double>>();
    
    // Make sure I get the same thing back.
    REQUIRE(a.size() == 5);
    for (int i = 0; i < 5; ++i) {
        REQUIRE(a.at(i) == 2*i);
    }
}

TEST_CASE("Numpy 1-D array can be used as a Playa::Vector<double>.") {
    // Build a numpy vector to test with.
    py::array_t<double> a(4);
    for (int i = 0; i < 4; ++i){
        a.mutable_at(i) = i + 3;
    }

    // Cross into python to call "from_numpy", then cast the result back.
    Vec v = bindings().attr("from_numpy")(a).cast<Vec>();
    a = py::array_t<double>();
    
    // Make sure I get the same thing back.
    for (int i = 0; i < 4; ++i) {
        REQUIRE(v[i] == i + 3);
    }
}

TEST_CASE("Numpy 2-D array can be used as a Playa::LinearOperator<double>."){
    // Built a numpy array to test with
    py::array_t<double> a({2,3});
    for (int i = 0; i < 2; ++i){
        for (int j = 0; j < 3; ++j) {
            a.mutable_at(i,j) = 10*i + j + 1;
        }
    }

    // Cross into python to call "from_numpy", then cast the result back. 
    LinOp A = bindings().attr("from_numpy")(a).cast<LinOp>();
    auto x = A.domain().createMember();
    auto y = A.range().createMember();

    // Do I get back the same thing?
    REQUIRE(A.range().dim() == 2);
    REQUIRE(A.domain().dim() == 3);

    x.zero();
    x[2] = 1.0;

    A.apply(x,y);
    
    REQUIRE(y[0] == 3.0);
    REQUIRE(y[1] == 13.0);

}


int main(int argc, char* argv[]){
    Teuchos::GlobalMPISession mpi(&argc, &argv);
    py::scoped_interpreter python;
    py::module_::import("site").attr("addsitedir")(QUIRK_SITE_PACKAGES);
    return Catch::Session().run(argc,argv);
}
