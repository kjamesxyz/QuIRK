#include <pybind11/pybind11.h>

#include "quirk/QuirkyPreconditioner.hpp"

#include "PlayaGenericRightPreconditioner.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaPreconditioner.hpp"
#include "PlayaPreconditionerFactory.hpp"

namespace py = pybind11;
using LinOp = Playa::LinearOperator<double>;

namespace quirk {

    namespace {

        using Teuchos::rcp;

        class QuirkyPreconditionerFactory : public Playa::PreconditionerFactoryBase<double> {
            public:
                // Hidden ctor
                QuirkyPreconditionerFactory(const std::string& name, const py::dict& params) : name_(std::move(name)), params_(params) {
                    // Get ready to catch python errors
                    std::string py_error; 
                    {
                        // Take Python's scope lock
                        py::gil_scoped_acquire gil;
                        try{
                            // We will need to call build_preconditioner
                            build_method_ = py::module_::import("quirk.registry").attr("build_preconditioner");
                        } catch(py::error_already_set& e){
                            // Extract python error
                            py_error = e.what();

                            // We need to keep these in memory for the error message to work properly. 
                            params_ = py::dict();
                            build_method_ = py::object();
                        }
                    }

                    // Throw the error in C++ if we found one.
                    if (!py_error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a preconditioner factory with name " + name_ + ": \n" + py_error);
                    }
                }

                // Hidden dtor
                ~QuirkyPreconditionerFactory() override {
                    if (Py_IsInitialized()){
                        // Take the scope lock.
                        py::gil_scoped_acquire gil;

                        // If we haven't left quirk, we may still need these.
                        params_ = py::dict();
                        build_method_ = py::object();
                    } else {
                        // Otherwise, we can drop them.
                        params_.release();
                        build_method_.release();
                    }
                }

                // Override Playa's createPreconditioner method to the build_preconditioner method from quirk.
                Playa::Preconditioner<double> createPreconditioner(const LinOp& A) const override {
                    // Initialize return
                    LinOp prec_op;
                    
                    // Get ready to catch python errors.
                    std::string py_error;
                    {
                        // Take Python's scope lock
                        py::gil_scoped_acquire gil;
                        try{
                            // Call build_preconditioner.
                            py::object py_prec = build_method_(name_, A, **params_);
                            prec_op = py::cast<LinOp>(py_prec);
                        } catch (py::error_already_set& e) {
                            // Extract Python error.
                            py_error = e.what();
                        }
                    }

                    // If we caught a python error, throw it.
                    if (!py_error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a preconditioner from the " + name_ + " factory: \n" + py_error);
                    }

                    Teuchos::RCP<Playa::PreconditionerBase<double>> prec_base = Teuchos::rcp(new Playa::GenericRightPreconditioner<double>(prec_op));
                    return Playa::Preconditioner<double>(prec_base);
                }

                // Make RCP think this is a Playa native. 
                GET_RCP(Playa::PreconditionerFactoryBase<double>);

                std::string describe() const override {
                    return Teuchos::toString(name_) + "preconditioner factory built from QuIRK.";
                }

            private:
                std::string name_;
                py::dict params_;
                py::object build_method_;
        };

    } // end anonymous namespace

    // Public-facing function to build a preconditioner factory.
    __attribute__((visibility("default")))
    Playa::PreconditionerFactory<double> getPreconditionerFactory(const std::string& name, const py::dict& params) {
        Teuchos::RCP<Playa::PreconditionerFactoryBase<double>> prec_fac_base = Teuchos::rcp(new QuirkyPreconditionerFactory(name,params));
        return Playa::PreconditionerFactory<double>(prec_fac_base);
    }

    // Not all preconditioner factories need parameters. Calling on just a name will pass in an empty dictionary of parameters. 
    Playa::PreconditionerFactory<double> getPreconditionerFactory(const std::string& name) {
        py::gil_scoped_acquire gil;
        py::dict noParams;
        return getPreconditionerFactory(name, noParams);
    }

} // end namespace QuIRK
