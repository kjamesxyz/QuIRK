/*
    Header-only set of testing utilities
*/

#pragma once

#include "PlayaEpetraVectorType.hpp"
#include "PlayaMPIComm.hpp"
#include "PlayaVectorSpaceDecl.hpp"
#include "PlayaVectorType.hpp"

// Helper to build a length-n vector space in C++ code.
inline Playa::VectorSpace<double> makeTestSpace(int n) {
    static Playa::VectorType<double> vecType = new Playa::EpetraVectorType();
    return vecType.createEvenlyPartitionedSpace(Playa::MPIComm::self(), n);
}
