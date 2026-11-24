#pragma once 

#include <pybind11/numpy.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaSimpleAddedOpDecl.hpp"
#include "PlayaSimpleAddedOpImpl.hpp"

namespace py = pybind11;

namespace quirk {
    class QuirkyLinearOperator{
        public:
            explicit QuirkyLinearOperator(Playa::LinearOperator<double> op);

            QuirkyLinearOperator add(const QuirkyLinearOperator& Q) const;

            int rows() const;
            int cols() const;

            const Playa::LinearOperator<double>& handle() const;

            py::array_t<double> apply(py::array_t<double, py::array::c_style | py::array::forcecast> py_x) const;
        
        private:
            Playa::LinearOperator<double> op_;
    };
} // end namespace quirk
