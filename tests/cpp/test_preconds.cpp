#include <catch2/catch_test_macros.hpp>
#include <pybind11/embed.h>

#include "quirk/quirk.hpp"

#include "Teuchos_ParameterList.hpp"
#include "Teuchos_ParameterXMLFileReader.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaLinearSolverBuilder.hpp"
#include "PlayaMatrixLaplacian1D.hpp"
#include "PlayaPreconditionerFactory.hpp"
#include "PlayaSimpleIdentityOpDecl.hpp"
#include "PlayaVectorDecl.hpp"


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
    ensureRuntime(); 
    Playa::VectorSpace<double> space = makeTestSpace(8);
    Playa::LinearOperator<double> PlayaI = Playa::identityOperator<double>(space);
    Playa::Vector<double> x = space.createMember();
    x.randomize();
    Playa::Vector<double> y = space.createMember();
    y.setToConstant(42.0);

    Playa::PreconditionerFactory<double> QIdenPrecFac = quirk::getPreconditionerFactory("Identity");
    Playa::Preconditioner<double> QIdenPrec = QIdenPrecFac.createPreconditioner(PlayaI);
    Playa::LinearOperator<double> QIden = QIdenPrec.right();
    Teuchos::RCP<Playa::LoadableMatrix<double>> QIdenMat = QIden.matrix();

    //Can I apply the linear operator?
    QIden.apply(x,y);
    //Does it do the right thing?
    REQUIRE(abs_err(x,y)==0.0);

    //Can I use the Preconditioner in a solver?
    Playa::LinearSolver<double> solver = Playa::LinearSolverBuilder::createSolver("belos-ifpack.xml");
    Teuchos::RCP<Playa::LinearSolverBase<double>> base = solver.ptr();
    base->setUserPrec(QIdenPrecFac);
    
}

TEST_CASE("QuIRK's JacobiPreconditioner test suite.", "[preconds]"){
    ensureRuntime();
    Playa::VectorSpace<double> space = makeTestSpace(8);
    Playa::LinearOperator<double> PlayaI = Playa::identityOperator<double>(space);
    Playa::Vector<double> x = space.createMember();
    x.randomize();
    Playa::Vector<double> y = space.createMember();
    y.setToConstant(42.0);

    Playa::PreconditionerFactory<double> QJacPrecFac = quirk::getPreconditionerFactory("Jacobi");
    Playa::Preconditioner<double> QJacPrec = QJacPrecFac.createPreconditioner(PlayaI);
    Playa::LinearOperator<double> QJac = QJacPrec.right();
    Teuchos::RCP<Playa::LoadableMatrix<double>> QJacMat = QJac.matrix();

    //Can I apply the linear operator?
    QJac.apply(x,y);
    //Does it do the right thing?
    REQUIRE(abs_err(x,y)==0.0);

    //Can I use the Preconditioner in a solver?
    Playa::LinearSolver<double> solver = Playa::LinearSolverBuilder::createSolver("belos-ifpack.xml");
    Teuchos::RCP<Playa::LinearSolverBase<double>> base = solver.ptr();
    base->setUserPrec(QJacPrecFac);
}

// TEST_CASE("QuIRK's IdentityPreconditioner test suite.", "[preconds]"){
//     // Make sure Python is running
//     ensureRuntime();

//     // Build vector space with helper.
//     Playa::VectorSpace<double> space = makeTestSpace(8);
//     // Playa's native identity operator.
//     Playa::LinearOperator<double> PlayaI = Playa::identityOperator<double>(space);
//     py::dict params; 
//     params["A"] = PlayaI;

//     // Build a preconditioner factory from QuIRK code.
//     Playa::PreconditionerFactory<double> QuirkyIFactory = quirk::getPreconditionerFactory("identity", params);
//     // Use Quirky preconditioner factory to build a preconditioner.
//     Playa::Preconditioner<double> QuirkyP = QuirkyIFactory.createPreconditioner(PlayaI);
//     // Grap the LinearOperator out of the preconditioner.
//     Playa::LinearOperator<double> qlop = QuirkyP.right();

//     Teuchos::RCP<Playa::LoadableMatrix<double>> qmat = qlop.matrix();


//     // Let's test.
//     Playa::Vector<double> x = space.createMember();
//     x.randomize();

//     Playa::Vector<double> y = space.createMember();
//     y.setToConstant(42.0);

//     qlop.apply(x,y);
//     // If y has been overwritten properly, it will be x.
//     REQUIRE(abs_err(x,y)==0.0);

// }

// TEST_CASE("QuIRK's JacobiPreconditioner test suite", "[preconds]"){
//     // Make sure Python is running
//     ensureRuntime();

//     // Build vector space with helper.
//     Playa::VectorSpace<double> space = makeTestSpace(8);

//     // Building a plop to give as a parameter
//     Playa::LinearOperator<double> PlayaI = Playa::identityOperator<double>(space);
//     py::dict params; 
//     params["A"] = PlayaI;


//     // Build a preconditioner factory from QuIRK code.
//     Playa::PreconditionerFactory<double> QuirkyJFactory = quirk::getPreconditionerFactory("Jacobi", params);
//     // Use Quirky preconditioner factory to build a preconditioner.
//     Playa::Preconditioner<double> QuirkyP = QuirkyJFactory.createPreconditioner(PlayaI);
//     // Extract the LinearOperator
//     Playa::LinearOperator<double> qlop = QuirkyP.right();


//     // Let's test.
//     Playa::Vector<double> x = space.createMember();
//     x.randomize();

//     Playa::Vector<double> y = space.createMember();
//     y.setToConstant(42.0);

//     // qlop.apply(x,y);
//     // REQUIRE(abs_err(x,y) == 0.0);
// }
