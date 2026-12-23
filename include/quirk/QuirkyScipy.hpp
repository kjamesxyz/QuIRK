#pragma once 

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>


#include "Epetra_CrsMatrix.h"
#include "Epetra_Map.h"
#include "Epetra_SerialComm.h"
#include "PlayaEpetraMatrix.hpp"
#include "PlayaEpetraVectorSpace.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaLinearOperatorBaseDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"
#include "PlayaVectorSpaceBaseDecl.hpp"

namespace py = pybind11;

namespace quirk {

    using DoubleArray = py::array_t<double, py::array::c_style | py::array::forcecast>;
    using IntArray = py::array_t<int, py::array::c_style | py::array::forcecast>;

    using EpMat = Playa::EpetraMatrix;
    using EpVecSpc = Playa::EpetraVectorSpace;
    using LinOp = Playa::LinearOperator<double>;
    using LinOpBase = Playa::LinearOperatorBase<double>;
    using VecSpc = Playa::VectorSpace<double>;
    using VecSpcBase = Playa::VectorSpaceBase<double>;

    LinOp wrapScipyCSR(int nRows, int nCols, const IntArray& indptr, const IntArray& indices, const DoubleArray& data);
}
