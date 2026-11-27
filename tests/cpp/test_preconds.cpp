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
    double distance(const Playa::Vector<double>& u, const Playa::Vector<double>& v) {
        Playa::Vector<double> diff = u.copy();
        diff.update(-1.0, v, 1.0);
        return diff.norm2();
    }

} // end namespace anonymous

TEST_CASE("QuIRK's IdentityPreconditioner test suite.", "[preconds]"){
    // Make sure Python is running
    ensureRuntime();

    Playa::VectorSpace<double> space = makeTestSpace(8);
    Playa::LinearOperator<double> PlayaI = Playa::identityOperator<double>(space);
    Playa::PreconditionerFactory<double> QuirkyIFactory = quirk::wrapQuirkyPreconditionerFactory("identity");
}
