#CMAKE FOR BINDINGS DIRECTORY

#define bindings as an object library
add_library(quirk_bindings OBJECT 
    bindings.cpp
    bindPlayaPreconditioner.cpp
    bindSundanceLinearProblem.cpp
)
#link the objects to pybind11 headers
target_link_libraries(quirk_bindings PUBLIC pybind11::module)
target_link_libraries(quirk_bindings PUBLIC pybind11::headers)

#include header-only files
target_include_directories(quirk_bindings PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/holders
    ${CMAKE_SOURCE_DIR}/src/quirk_core/trampolines/
    ${CMAKE_SOURCE_DIR}/src/quirk_core/tests/include
)

#set PIC
set_target_properties(quirk_bindings PROPERTIES POSITION_INDEPENDENT_CODE ON)
