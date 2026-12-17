#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/tramp_linalg.hpp"
#include "PlayaSimpleAddedOpDecl.hpp"
#include "PlayaSimpleAddedOpImpl.hpp"
#include "PlayaEpetraVector.hpp"
#include "Epetra_Vector.h"

namespace py = pybind11;

// namespace quirk{
//     namespace {
//         class PyVector : public Playa::Vector<double>{
//             public:
//                 PyVector(py::object vec) : vec_(std::move(vec));
                
//                 ~PyVector() override {
//                     if (Py_IsInitialized()){
//                         py::gil_scoped_acquire gil;
//                         vec_ = py::object();
//                     } else {
//                         vec_.release();
//                     }
//                 }
//             private:
//                 py::object vec_;
//         }
//     } // end anonymous namespace
// } // end namespace quirk
