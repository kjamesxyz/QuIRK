#pragma once 

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace quirk {
    Playa::LinearOperator<double> buildIdentity(const Playa::VcetorSpace<double>& vecSpace);
} // end namespace quirk
