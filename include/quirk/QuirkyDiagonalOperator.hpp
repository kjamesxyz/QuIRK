#pragma once 

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace quirk {
    Playa::LinearOperator<double> makeDiagonalOperator(
        const Playa::Vector<double>& diag,
        const Playa::VectorSpace<double>& space
    );

    long diagonalApplyCount();
    void resetDiagonalApplyCount();
} // end namespace quirk
