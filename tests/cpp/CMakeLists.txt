#CMAKE FOR FULL QUIRK_CPP_TESTS TARGET
#Designed to be an assembly point with no inherent source code of its own

#define bindings as an object library
add_library(quirk_cpp_tests OBJECT 
    test_precond_call.cpp
)

#link the objects to pybind11 headers
target_link_libraries(quirk_cpp_tests PUBLIC pybind11::module)
target_link_libraries(quirk_cpp_tests PUBLIC pybind11::headers)

#include header-only files
target_include_directories(quirk_cpp_tests PUBLIC 
    ${CMAKE_SOURCE_DIR}/src/quirk_core/bindings  
    ${CMAKE_SOURCE_DIR}/src/quirk_core/bindings/holders
    ${CMAKE_SOURCE_DIR}/src/quirk_core/trampolines/
)

#set PIC
set_target_properties(quirk_cpp_tests PROPERTIES POSITION_INDEPENDENT_CODE ON)
