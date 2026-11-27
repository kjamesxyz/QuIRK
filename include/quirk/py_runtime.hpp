// header to start only one embedded interpreter.
#pragma once 

#include <pybind11/embed.h>

namespace quirk {
    // The C++ user will call this method to start the python interpreter.
    class __attribute__((visibility("hidden"))) PythonRuntime {
        public: 
            // Constructor allows for optional install pathway
            explicit PythonRuntime(const std::string& extraPath = "") {
                namespace py = pybind11; 

                // Python errors will be interpreted by C++ as strings
                std::string error;
                try{
                    // Tell the embeded interpreter about your virtual environment.
                    py::exec(R"(
                        import os, sys, site
                        venv = os.environ.get("VIRTUAL_ENV")
                        if venv: 
                            site.addsitedir(os.path.join(venv, "lib", "python%d.%d" % sys.version_info[:2], "site-packages"))
                        )");

                    // Make user directory importable
                    if (!extraPath.empty()) {
                        py::module_::import("sys").attr("path").attr("insert")(0,extraPath);
                    }
                    
                    // Import quirk
                    py::module_::import("quirk");

                } catch (py::error_already_set& e) {
                    error = e.what();
                }

                if (!error.empty()) {
                    throw std::runtime_error(
                        "QuIRK could not start Python or import quirk: \n" + error + 
                        "\nIs the virtual environment where quirk is installed active?"
                    );
                }
            }

            //Allow C++ to easily import their own python module.
            void importPyModule(const std::string& moduleName) {
                pybind11::module_::import(moduleName.c_str());
            }
        
        private:
            pybind11::scoped_interpreter interpreter_;
    };

} // end namespace quirk
