#include "QuirkySolver.hpp"

using namespace Playa;
using namespace Teuchos;

QuirkySolver::QuirkySolver(const ParameterList& params, const string& name) : 
                           LinearSolverBase<double>(params, name),
                           usePrecond_(false)
    {
        
    }
