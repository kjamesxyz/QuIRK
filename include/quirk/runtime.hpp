/*
    Header-only manager for Python's interface while using QuIRK
*/

#pragma once 

#include <pybind11/embed.h>

namespace py = pybind11;

namespace quirk {
    // The user shouldn't have to worry about this communication, so we leave it hidden.
    class __attribute__((visibility("hidden"))) PythonRuntime {
        public:
            // Helper for displaying python errors in a readable format from C++. 
            explicit PythonRuntime(const std::string& extraPath = ""){
                namespace py = pybind11;

                std::string py_error;
                try {
                    py::exec(R"(
                        import os, sys, site 
                        venv = os.environ.get("VIRTUAL_ENV")
                        if venv:
                            site.addsitedir(os.path.join(venv, "lib", "python%d.%d" % sys.version_info[:2], "site-packages"))
                            )"
                        );

                    if (!extraPath.empty()){
                        py::module_::import("sys").attr("path").attr("insert")(0,extraPath);
                    }

                    py::module_::import("quirk");
                } catch (py::error_already_set& e) {
                    py_error = e.what();
                }

                if (!py_error.empty()) {
                    throw std::runtime_error(
                        "QuIRK could not start Python or import quirk : \n" + py_error + 
                        "\nIs the virtual environment where quirk is installed active?"
                    );
                }
            }

        private:
            py::scoped_interpreter interpreter_; 
    };
} // end quirk namespace
