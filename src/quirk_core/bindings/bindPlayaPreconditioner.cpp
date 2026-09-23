#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "PlayaHandle.hpp"
#include "PlayaPreconditioner.hpp"
#include "PlayaPreconditionerFactory.hpp"
#include "PlayaPreconditionerSettingsBase.hpp"
#include "Teuchos_ParameterList.hpp"
#include "Teuchos_XMLParameterListHelpers.hpp"

namespace py = pybind11;
using namespace Playa;

static PreconditionerFactory<double> buildPrecondFactoryFromParams(const Teuchos::ParameterList& params){
    throw std::runtime_error("build_factory isn't connected yet.");
}

PreconditionerFactory<double> build_precond_factory_from_params(const std::string& xml){
    Teuchos::ParameterList params = *Teuchos::getParametersFromXmlString(xml);
    return buildPrecondFactoryFromParams(params);
}

void bind_PlayaPreconditioner(py::module_& m){
    using Playa::Preconditioner; 
    using Playa::PreconditionerFactory; 
    using Teuchos::ParameterList;

    /* Binding for the Preconditioner class */
    py::class_<Preconditioner<double>>(m, "Preconditioner")
    // No init here. This makes pythons expose the constructor.

    /* Do these methods do anything? */
    // Python doesn't have overrloading on input types, so we use the following
    // .def("change_parameter", 
    //      py::overload_cast<const std::string&, const double&>(&Preconditioner<double>::changeParameter),
    //      py::arg("name"), py::arg("value"),
    //      "Change the value of a double-valued parameter.")
    // .def("change_parameter",
    //      py::overload_cast<const std::string&, int>(&Preconditioner<double>::changeParameter),
    //      py::arg("name"), py::arg("value"),
    //      "Change the value of an int-valued parameter.")
    
    .def("left", &Preconditioner<double>::left, "Return the left preconditioning operator, if there is one.")
    .def("right", &Preconditioner<double>::right, "Return the right preconditioning operator, if there is one.")
    .def("is_two_sided", &Preconditioner<double>::isTwoSided, "True when both left and right are defined.")
    .def("has_left", &Preconditioner<double>::hasLeft, "True when left is defined.")
    .def("has_right", &Preconditioner<double>::hasRight, "True when right is defined.")
    .def("is_identity", &Preconditioner<double>::isIdentity, "True when neither left nor right is defined.");

    /* Binding for the Preconditioner Factory class */
    py::class_<PreconditionerFactory<double>>(m, "PreconditionerFactory")
    // Again, no init here. This makes python expose the constructor.
    .def("create_preconditioner", 
         &PreconditionerFactory<double>::createPreconditioner, 
         py::arg("A"),
         py::call_guard<py::gil_scoped_release>(), //allows other threads to run python code while this is building
         "Build (or recycle) the preconditioner for operator A.")
    .def("set_recycle", 
         &PreconditionerFactory<double>::setRecycle,
         py::arg("recycle"),
         "If true, reuse the cached preconditioner across all calls.");

    /* Python-side method that QuIRK users call to build the C++ Preconditioner*/
    m.def("build_factory", 
          &build_precond_factory_from_params, 
          py::arg("xml"), 
          "Parses xml file to build a Playa::PreconditionerFactory.");
    
}

void bind_toPList(py::module_& m){
    using Playa::PreconditionerSettingsBase;
    
}
