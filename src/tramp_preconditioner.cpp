#include <pybind11/pybind11.h>

#include "quirk/tramp_preconditioner.hpp"

#include "PlayaGenericRightPreconditioner.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaPreconditioner.hpp"
#include "PlayaPreconditionerFactory.hpp"

namespace py = pybind11;


namespace quirk {

    namespace { 
        using Teuchos::rcp;

        // Helper class to convert native python QuIRK PreconditionerFactories into Playa PreconditionerFactories
        class QuirkyPreconditionerFactory : public Playa::PreconditionerFactoryBase<double> {
            public:
                QuirkyPreconditionerFactory(const std::string& name, const py::dict& params) : name_(std::move(name)), params_(params) {
                    // Collect python errors
                    std::string error;
                    {
                        // Take the scope lock
                        py::gil_scoped_acquire gil;
                        try {
                            build_ = py::module_::import("quirk.preconditioner").attr("build_precond_from_handle");
                            py::module_::import("quirk.preconditioner_registry").attr("build_preconditioner_factory");
                            py::module_::import("quirk.preconditioner_registry").attr("build_preconditioner");
                        } catch(py::error_already_set& e){
                            error = e.what();
                            
                            // Hold lock for error message
                            build_ = py::object();
                            params_ = py::dict();
                        }
                    }

                    // Throw as C++ error
                    if (!error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a preconditioner factory with name " + name_ + ": \n" + error);
                    }
                }

                ~QuirkyPreconditionerFactory() override {
                    if (Py_IsInitialized()){
                        // Take the scope lock and drop references.
                        py::gil_scoped_acquire gil;
                        build_ = py::object();
                        params_ = py::dict();
                    } else {
                        build_.release();
                        params_.release();
                    }
                }

                Playa::Preconditioner<double> createPreconditioner(const Playa::LinearOperator<double>& A) const override {
                    Playa::LinearOperator<double> rtn;
                    std::string error;
                    {
                        // Take scope lock
                        py::gil_scoped_acquire gil;
                        try{
                            py::module_::import("quirk.preconds.prec_identity");
                            py::module_::import("quirk.preconds.prec_jacobi");
                            py::object result = build_(name_, A, params_);

                            rtn = py::cast<Playa::LinearOperator<double>>(result);
                        } catch (py::error_already_set& e){
                            error = e.what();
                        }
                    }

                    if (!error.empty()) {
                        // Throw C++ error
                        throw std::runtime_error("QuIRK could not build preconditioner '" + name_ + "': \n" + error);
                    }

                    Teuchos::RCP<Playa::PreconditionerBase<double>> impl = Teuchos::rcp(new Playa::GenericRightPreconditioner<double>(rtn));
                    return Playa::Preconditioner<double>(impl);
                }

                GET_RCP(Playa::PreconditionerFactoryBase<double>);

                std::string describe() const override {
                    return "Preconditioner factory built from QuIRK.";
                }

            private:
                std::string name_;  // registry name
                py::dict params_;   // keyword arguments for Python recipe
                py::object build_;  // handle

        };

    } // end namespace anonymous


    // User-level function to get a PreconditionerFactory from QuIRK
    __attribute__((visibility("default")))
    Playa::PreconditionerFactory<double> getPreconditionerFactory(const std::string& name, const py::dict& params) {
        Teuchos::RCP<Playa::PreconditionerFactoryBase<double>> impl = Teuchos::rcp(new QuirkyPreconditionerFactory(name, std::move(params)));
        return Playa::PreconditionerFactory<double>(impl);
    }

    Playa::PreconditionerFactory<double> getPreconditionerFactory(const std::string& name) {
        // Take scope lock so we can make an empty dictionary
        py::gil_scoped_acquire gil;
        py::dict noParams;
        return getPreconditionerFactory(name, noParams);
    }


} // end namespace quirk
