#include <pybind11/pybind11.h>

#include "py_operations.hpp"

#include "PlayaLinearOpWithSpacesDecl.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"

namespace py = pybind11;

namespace quirk {

namespace {
    class PyApply : public Playa::LinearOpWithSpaces<double> {
        public: 
            PyApply(py::object obj, const Playa::VectorSpace<double>& domain, const Playa::VectorSpace<double>& range, const std::string& method) :
                Playa::LinearOpWithSpaces<double>(domain, range), 
                obj_(std::move(obj)),
                method_(method){
                    // Take Python's scope lock
                    py::gil_scoped_acquire gil;

                    // Fetch python's bound method.
                    callable_ = obj_.attr(method_.c_str());
                }

            // Since we are interfering with Python's scope lock so much, crashes could occur.
            // This special deconstructor will require Python's scope lock in order to release information to prevent crashing.
            ~PyApply() override {
                if (Py_IsInitialized()) {
                    //Take Python's scope lock
                    py::gil_scoped_acquire gil;
                    callable_ = py::object();
                    obj_ = py::object();
                } else {
                    callable_.release();
                    obj_.release();
                }
            }

            void apply(Teuchos::ETransp applyType, const Playa::Vector<double>& in, Playa::Vector<double> out) const override{
                // Collecting Python errors as strings
                std::string error;
                {
                    //Take Python's scope lock
                    py::gil_scoped_acquire gil;
                    try{
                        // First grab handles for incoming Python objects
                        callable_(py::cast(in), py::cast(out));
                    } catch (py::error_already_set& e){
                        error = e.what();
                    }
                }

                // Throw python error as a C++ error
                if (!error.empty()) {
                    throw std::runtime_error("Python " + method_ + "() raised an exception:\n" + error);
                }
            }

        private:
            py::object obj_;        //User's python object
            std::string method_;    //Name of bound apply method used for readability in error messages
            py::object callable_;   //Actual bound method of user's python object.
    };
}// end anonymous namespace


    // Public-facing "bridge"
    Playa::LinearOperator<double> buildFromQuIRK(py::object obj,
                                            const Playa::VectorSpace<double>& domain,
                                            const Playa::VectorSpace<double>& range,
                                            const std::string& method){
        return Teuchos::rcp(new PyApply(std::move(obj), domain, range, method));
    }

} // end namespace quirk
