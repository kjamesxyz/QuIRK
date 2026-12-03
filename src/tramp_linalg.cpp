#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/tramp_linalg.hpp"
#include "PlayaSimpleAddedOpDecl.hpp"
#include "PlayaSimpleAddedOpImpl.hpp"
#include "PlayaEpetraVector.hpp"
#include "Epetra_Vector.h"

namespace py = pybind11;

// namespace quirk {
//     // Helper class to convert native python QuIRK LinearOperator into Playa LinearOperator
//     class QuirkyLinearOperator {
//         public:
//             // Instantiated from a Playa::LinearOperator handle
//             explicit QuirkyLinearOpeartor(Playa::LinearOperator<double> op) : op_(std::move(op)) {}

//             // Overload addition of linops
//             QuirkyLinearOperator  add(const QuirkyLinearOperator& Q) const {
//                 return QuirkyLinearOperator(op_ + Q.op_);
//             }

//             int rows() const {return op_.range().dim();}
//             int cols() const {return op_.domain().dim();}
//         private: 
//             Playa::LinearOperator<double> op_;
//     }
    
    // QuirkyLinearOperator::QuirkyLinearOperator(Playa::LinearOperator<double> op) : op_(std::move(op)) {}

    // QuirkyLinearOperator QuirkyLinearOperator::add(const QuirkyLinearOperator& Q) const {
    //     return QuirkyLinearOperator(op_ + Q.op_);
    // }

    // int QuirkyLinearOperator::rows() const {
    //     return op_.range().dim();
    // }

    // int QuirkyLinearOperator::cols() const {
    //     return op_.domain().dim();
    // }

    // py::array_t<double> QuirkyLinearOperator::apply(py::array_t<double, py::array::c_style | py::array::forcecast> x) const {
        
    //     Playa::Vector<double> playa_x = op_.domain().createMember();
    //     py::array_t<double> python_y(rows());

    //     // Using references for every ounce of efficiency I can squeak out here.
    //     // Force python to let its guard down.
    //     const double* xin = x.data();
    //     double* yout = python_y.mutable_data();
    //     {
    //         // Let Python keep running during this process.
    //         py::gil_scoped_release release;

    //         // We have to go all the way down to Epetra for this
    //         Epetra_Vector& epetra_x = Playa::EpetraVector::getConcrete(playa_x);

    //         // Copy the values for the epetra vector into the xin object
    //         std::memcpy(epetra_x.Values(), xin, sizeof(double)*cols());

    //         // Apply in playa
    //         Playa::Vector<double> playa_y = op_ * playa_x;

    //         // Cast into the epetra_y object.
    //         const Epetra_Vector& epetra_y = Playa::EpetraVector::getConcrete(static_cast<const Playa::Vector<double>&>(playa_y));

    //         //Dump epetra_y into a python object yout.
    //         std::memcpy(yout, epetra_y.Values(), sizeof(double)*rows());
    //     }

    //     return python_y;
    // }

    // const Playa::LinearOperator<double>& QuirkyLinearOperator::handle() const {
    //     return op_;
    // }
// } // end namespace quirk

