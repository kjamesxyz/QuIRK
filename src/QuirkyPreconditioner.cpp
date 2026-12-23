#include <pybind11/pybind11.h>

#include "quirk/QuirkyPreconditioner.hpp"

// #include "Playa"


// class QuirkyLinearOperator : public Paya::LinearOperator<double> {
//     public: 
//         using Playa::LinearOperator<double>::LinearOperator;
//         void apply(const Vector& x, Vector& out) const override {
//             PYBIND11_OVERRIDE_PURE(void, Playa::LinearOperator<double>, apply, x, out);
//         }
// };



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
                // ctor
                QuirkyPreconditionerFactory(const std::string& name, const py::dict& params) : name_(std::move(name)), params_(params) {
                    // Helper for collecting python errors
                    std::string py_error; 
                    {
                        // Take Python's scope lock
                        py::gil_scoped_acquire gil;
                        try{
                            // build_factory_method_ = py::module_::import("quirk.registry").attr("build_preconditioner_factory");
                            build_method_ = py::module_::import("quirk.registry").attr("build_preconditioner");
                        } catch(py::error_already_set& e){
                            py_error = e.what();

                            // We need to hold on to the lock for the error message to work.
                            params_ = py::dict();
                            build_method_ = py::object();
                        }
                    }

                    // If we caught a python error, throw it.
                    if (!py_error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a preconditioner factory with name " + name_ + ": \n" + py_error);
                    }
                }

                //dtor
                ~QuirkyPreconditionerFactory() override {
                    if (Py_IsInitialized()){
                        // Take the scope lock and drop all references.
                        py::gil_scoped_acquire gil;
                        params_ = py::dict();
                        // build_factory_method_ = py::object();
                        build_method_ = py::object();
                    } else {
                        params_.release();
                        // build_factory_method_.release();
                        build_method_.release();
                    }
                }

                // Silent override of Playa's createPreconditioner method. 
                Playa::Preconditioner<double> createPreconditioner(const LinOp& A) const override {
                    LinOp prec_op;
                    
                    // Helper for collecting python errors
                    std::string py_error;
                    {
                        py::gil_scoped_acquire gil;
                        try{
                            py::object py_prec = build_method_(name_, A, **params_);
                            prec_op = py::cast<LinOp>(py_prec);
                        } catch (py::error_already_set& e) {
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
                // py::object build_factory_method_;
                py::object build_method_;
        };

    } // end anonymous namespace

    __attribute__((visibility("default")))
    Playa::PreconditionerFactory<double> getPreconditionerFactory(const std::string& name, const py::dict& params) {
        Teuchos::RCP<Playa::PreconditionerFactoryBase<double>> prec_fac_base = Teuchos::rcp(new QuirkyPreconditionerFactory(name,params));
        return Playa::PreconditionerFactory<double>(prec_fac_base);
    }

    Playa::PreconditionerFactory<double> getPreconditionerFactory(const std::string& name) {
        py::gil_scoped_acquire gil;
        py::dict noParams;
        return getPreconditionerFactory(name, noParams);
    }

} // end namespace QuIRK
