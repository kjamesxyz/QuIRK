#pragma once 

#include "PlayaEpetraVectorType.hpp"
#include "PlayaMPIComm.hpp"
#include "PlayaVectorSpaceDecl.hpp"
#include "PlayaVectorType.hpp"

// Helper that builds a length-n vector space. Used in C++ tests.
inline Playa::VectorSpace<double> makeTestSpace(int n){
    static Playa::VectorType<double> vecType = new Playa::EpetraVectorType();
    return vecType.createEvenlyPartitionedSpace(Playa::MPIComm::self(), n);
}
