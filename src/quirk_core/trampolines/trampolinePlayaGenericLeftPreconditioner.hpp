#include <pybind11/pybind11.h>
#include "PlayaGenericLeftPreconditioner.hpp"

namespace py = pybind11; 
using namespace Playa;
 
template <class Scalar>
class PyGenericLeftPreconditioner : public GenericLeftPreconditioner<Scalar> {
    public: 
        LinearOperator<Scalar> left() const override {
            PYBIND11_OVERRIDE(
                LinearOperator<Scalar>, //return type
                GenericLeftPreconditioner<Scalar>, //parent class name
                left //method name
            );
        }
};
