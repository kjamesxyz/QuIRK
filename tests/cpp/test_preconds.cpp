#include <catch2/catch_test_macros.hpp>
#include <pybind11/embed.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaPreconditionerFactory.hpp"
#include "PlayaSimpleIdentityOpDecl.hpp"
#include "PlayaVectorDecl.hpp"

#include "py_linalg.hpp"
#include "py_operations.hpp"
#include "py_preconditioner.hpp"
#include "py_runtime.hpp"
#include "utils_testing.hpp"

namespace py = pybind11;

namespace {

    // Boot up python
    void ensureRuntime() {
        static bool tried_startup = false;
        static quirk::PythonRuntime* runtime = nullptr;
        static std::string startupError;
        if (!tried_startup) {
            tried_startup = true;
            try{
                runtime = new quirk::PythonRuntime();
            } catch (const std::exception& e) {
                startupError = e.what();
            }
        }
        if (runtime == nullptr){
            // Start must have failed
            throw std::runtime_error(startupError);
        }
    }

    // Helper for measuring errors
    double abs_err(const Playa::Vector<double>& u, const Playa::Vector<double>& v) {
        Playa::Vector<double> diff = u.copy();
        diff.update(-1.0, v, 1.0);
        return diff.norm2();
    }

} // end namespace anonymous

TEST_CASE("QuIRK's IdentityPreconditioner test suite.", "[preconds]"){
    // Make sure Python is running
    ensureRuntime();

    // Build vector space with helper.
    Playa::VectorSpace<double> space = makeTestSpace(8);
    // Playa's native identity operator.
    Playa::LinearOperator<double> PlayaI = Playa::identityOperator<double>(space);

    // Build a preconditioner factory from QuIRK code.
    Playa::PreconditionerFactory<double> QuirkyIFactory = quirk::wrapQuirkyPreconditionerFactory("identity");
    // Use Quirky preconditioner factory to build a preconditioner.
    Playa::Preconditioner<double> QuirkyP = QuirkyIFactory.createPreconditioner(PlayaI);
    // Grap the LinearOperator out of the preconditioner.
    Playa::LinearOperator<double> qlop = QuirkyP.right();


    // Let's test.
    Playa::Vector<double> x = space.createMember();
    x.randomize();

    Playa::Vector<double> y = space.createMember();
    y.setToConstant(42.0);

    qlop.apply(x,y);
    // If y has been overwritten properly, it will be x.
    REQUIRE(abs_err(x,y)==0.0);
}

TEST_CASE("QuIRK's JacobiPreconditioner test suite", "[preconds]"){
    // Make sure Python is running
    ensureRuntime();

    // Build vector space with helper.
    Playa::VectorSpace<double> space = makeTestSpace(8);

    // Building a plop to give as a parameter
    Playa::LinearOperator<double> PlayaI = Playa::identityOperator<double>(space);
    py::dict params; 
    params["A"] = PlayaI;


    // Build a preconditioner factory from QuIRK code.
    Playa::PreconditionerFactory<double> QuirkyJFactory = quirk::wrapQuirkyPreconditionerFactory("Jacobi");
    // Use Quirky preconditioner factory to build a preconditioner.
    Playa::Preconditioner<double> QuirkyP = QuirkyJFactory.createPreconditioner(PlayaI);
    // Extract the LinearOperator
    Playa::LinearOperator<double> qlop = QuirkyP.right();



    // Let's test.
    Playa::Vector<double> x = space.createMember();
    x.randomize();

    Playa::Vector<double> y = space.createMember();
    y.setToConstant(42.0);


}
