/*
    Teaches pybind Teuchos' RCP smart pointer system.
*/
#include <pybind11/pybind11.h>
#include "Teuchos_RCP.hpp"

PYBIND11_DECLARE_HOLDER_TYPE(T, Teuchos::RCP<T>)
