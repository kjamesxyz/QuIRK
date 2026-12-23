#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/QuirkyLinearOperator.hpp"

// #include "PlayaLinearOperatorDecl.hpp"

// namespace py = pybind11;

// class QuirkyLinearOperator : public Paya::LinearOperator<double> {
//     public: 
//         using Playa::LinearOperator<double>::LinearOperator;
//         void apply(const Vector& x, Vector& out) const override {
//             PYBIND11_OVERRIDE_PURE(void, Playa::LinearOperator<double>, apply, x, out);
//         }
// }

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
    namespace {
        class QuirkyLinearOperator : public Plopspc {
            public:
                QuirkyLinearOperator(py::object qlop, const Pvecspc& domain, const Pvecspc& range) :
                Plopspc(domain, range), 
                qlop_(std::move(qlop)) {

                    std::string py_error;
                    {
                        py::gil_scoped_acquire gil;
                        try {
                            apply_ = qlop_.attr("apply");
                        } catch(py::error_already_set& e) {
                            py_error = e.what();

                            apply_ = py::object();
                        }
                    }

                    if (!py_error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a linear operator:/n" + py_error);
                    }
                }

                ~QuirkyLinearOperator() override {
                    if (Py_IsInitialized()){
                        py::gil_scoped_acquire gil;
                        apply_ = py::object();
                    } else {
                        apply_.release();
                    }
                }

                void apply(Teuchos::ETransp applyType, const Pvec& in, Pvec out) const override {
                    std::string py_error;
                    {
                        py::gil_scoped_acquire gil;
                        try {
                            apply_(py::cast(in), py::cast(out));
                        } catch (py::error_already_set& e) {
                            py_error = e.what();
                        }
                    }

                    if (!py_error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a linear operator with name:/n" + py_error);
                    }
                }

            private:
                py::object qlop_;
                py::object apply_;
        };
    } // end anonymous namespace

    __attribute__((visibility("default")))
    Plop getLinearOperator(py::object qlop, const Pvecspc& domain, const Pvecspc& range) {
        Teuchos::RCP<Plopspc> impl = Teuchos::rcp(new QuirkyLinearOperator(std::move(qlop), domain, range));
        return Plop(impl);
    }



} // end quirk namespace 
