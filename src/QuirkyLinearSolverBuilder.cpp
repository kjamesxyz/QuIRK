#include <pybind11/pybind11.h>

#include "quirk/QuirkyLinearSolverBuilder.hpp"

#include "PlayaFGMRESSolver.hpp"
#include "PlayaLinearSolverImpl.hpp"
#include "Teuchos_ParameterList.hpp"
#include "Teuchos_RCP.hpp"

namespace py = pybind11;

namespace quirk {
    using ParamList = Teuchos::ParameterList; // Does this need to be in the namespace? 

    // Creates a FGMRES solver that uses precFac as the preconditioner factory. 
    __attribute__((visibility("default")))
    LinSolver createSolver(const PrecFac& precFac, int maxIters, double tol, int restart) {
        ParamList params("FGMRES");
        params.set("Max Iterations", maxIters);
        params.set("Tolerance", tol);
        params.set("Restart", restart);
        params.set("Verbosity", 0);

        Teuchos::RCP<Playa::LinearSolverBase<double>> solver = Teuchos::rcp(new Playa::FGMRESSolver(params, precFac));
        return LinSolver(solver);
    }

} // end quirk namespace
