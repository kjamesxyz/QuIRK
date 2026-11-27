#include <pybind11/pybind11.h>

#include "py_preconditioner.hpp"

#include "PlayaGenericRightPreconditioner.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaPreconditioner.hpp"
#include "PlayaPreconditionerFactory.hpp"

namespace py = pybind11;


namespace quirk {

    namespace { 
        using Teuchos::rcp;

        class QuirkyPreconditionerFactory : public Playa::PreconditionerFactoryBase<double> {
            public:
                QuirkyPreconditionerFactory(std::string name, const py::dict& params) : name_(std::move(name)), params_(params) {
                    // Collect python errors
                    std::string error;
                    {
                        // Take the scope lock
                        py::gil_scoped_acquire gil;
                        try {
                            entry_ = py::module_::import("quirk.preconditioner").attr("build_precond_from_handle");
                            py::module_::import("quirk.preconditioner_registry").attr("build_preconditioner")(name_);
                        } catch(py::error_already_set& e){
                            error = e.what();
                            
                            // Hold lock for error message
                            entry_ = py::object();
                            params_ = py::dict();
                        }
                    }

                    // Throw as C++ error
                    if (!error.empty()) {
                        throw std::runtime_error("QuIRK cannot create a preconditioner factory '" + name_ + "': \n" + error);
                    }
                }

                ~QuirkyPreconditionerFactory() override {
                    if (Py_IsInitialized()){
                        // Take the scope lock and drop references.
                        py::gil_scoped_acquire gil;
                        entry_ = py::object();
                        params_ = py::dict();
                    } else {
                        entry_.release();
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
                            py::object result = entry_(name_, A, params_);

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
                py::object entry_;  // handle

        };

    } // end namespace anonymous

    Playa::PreconditionerFactory<double> wrapQuirkyPreconditionerFactory(const std::string& name, const py::dict& params) {
        Teuchos::RCP<Playa::PreconditionerFactoryBase<double>> impl = Teuchos::rcp(new QuirkyPreconditionerFactory(name, std::move(params)));
        return Playa::PreconditionerFactory<double>(impl);
    }

    Playa::PreconditionerFactory<double> wrapQuirkyPreconditionerFactory(const std::string& name) {
        // Take scope lock so we can make an empty dictionary
        py::gil_scoped_acquire gil;
        py::dict noParams;
        return wrapQuirkyPreconditionerFactory(name, noParams);
    }


} // end namespace quirk
