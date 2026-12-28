/*
    Header for QuirkyDiagonalOperator.cpp
*/

#pragma once 

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace quirk {
    // Builds a diagonal LinearOperator with nonzero entries given by diag. Also requires space. 
    Playa::LinearOperator<double> makeDiagonalOperator(
        const Playa::Vector<double>& diag,
        const Playa::VectorSpace<double>& space
    ); // Maybe inherit space from diag in future version?

    // Testing utility to track number of times it has been applied
    long diagonalApplyCount();
    // Testing utility to reset the diagonalApplyCount() counter
    void resetDiagonalApplyCount();
    
} // end namespace quirk
