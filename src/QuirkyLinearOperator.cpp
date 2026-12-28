#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/QuirkyLinearOperator.hpp"

#include "Epetra_Comm.h"
#include "Epetra_CrsMatrix.h"
#include "Epetra_Map.h"
#include "Epetra_Vector.h"
#include "PlayaEpetraMatrix.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaLinearOpWithSpacesDecl.hpp"
#include "PlayaVectorDecl.hpp"
#include "Teuchos_BLAS_types.hpp"

#ifndef HAVE_TEUCHOS_EXPLICIT_INSTANTIATION
#include "PlayaLinearOperatorImpl.hpp"
#endif

namespace py = pybind11;
using Plopspc = Playa::LinearOpWithSpaces<double>;
using Plop = Playa::LinearOperator<double>;
using Pvecspc = Playa::VectorSpace<double>;
using Pvec = Playa::Vector<double>;

namespace quirk {
    // Does this anonymous namespace really need to be inside of quirk's namespace?
    namespace {
        class QuirkyLinearOperator : public Plopspc {
            public:
                // Anonymous ctor
                QuirkyLinearOperator(py::object qlop, const Pvecspc& domain, const Pvecspc& range) :
                Plopspc(domain, range), 
                qlop_(std::move(qlop)) {
                    
                    // Get ready to catch Python errors
                    std::string py_error;
                    {
                        // Take Python's scope lock.
                        py::gil_scoped_acquire gil;
                        try {
                            // Grab python's apply method. 
                            apply_ = qlop_.attr("apply");
                        } catch(py::error_already_set& e) {
                            // Extract python errors encountered. 
                            py_error = e.what();
                            
                            // We need to keep apply_ in memory to print the errors.
                            apply_ = py::object();
                        }
                    }

                    // Throw the python error in C++ if we found one.
                    if (!py_error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a linear operator:/n" + py_error);
                    }
                }

                // Anonymous dtor
                ~QuirkyLinearOperator() override {
                    if (Py_IsInitialized()){
                        // If we haven't left quirk, we need to keep apply_ in memory.
                        py::gil_scoped_acquire gil;
                        apply_ = py::object();
                    } else {
                        // Otherwise, we can dump it.
                        apply_.release();
                    }
                }

                // Override Playa's apply method with the apply method written in Python
                void apply(Teuchos::ETransp applyType, const Pvec& in, Pvec out) const override {
                    // Get ready to catch python errors.
                    std::string py_error;
                    {
                        // Take Python's scope lock
                        py::gil_scoped_acquire gil;
                        try {
                            // Call the Python apply method 
                            apply_(py::cast(in), py::cast(out));
                        } catch (py::error_already_set& e) {
                            // Extract Python errors if they came up.
                            py_error = e.what();
                        }
                    }

                    // Throw the Python error in C++ if we found one.
                    if (!py_error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a linear operator with name:/n" + py_error);
                    }
                }

            private:
                py::object qlop_;
                py::object apply_;
        };
    } // end anonymous namespace

    // Public-facing ctor 
    __attribute__((visibility("default")))
    Plop getLinearOperator(py::object qlop, const Pvecspc& domain, const Pvecspc& range) {
        Teuchos::RCP<Plopspc> impl = Teuchos::rcp(new QuirkyLinearOperator(std::move(qlop), domain, range));
        return Plop(impl);
    }



} // end quirk namespace 
