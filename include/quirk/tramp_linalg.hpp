#pragma once 

#include <pybind11/numpy.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaSimpleAddedOpDecl.hpp"
#include "PlayaSimpleAddedOpImpl.hpp"
#include "PlayaVectorSpaceDecl.hpp"

namespace py = pybind11;

namespace quirk {

    // Helper class to convert 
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

    Playa::LinearOperator<double> buildFromPythonLinearOperator(pybind11::object obj,
                                                                const Playa::VectorSpace<double>& domain,
                                                                const Playa::VectorSpace<double>& range,
                                                                const std::string& method = "apply");
} // end namespace quirk
