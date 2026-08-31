#CMAKE FOR TRAMPOLINES DIRECTORY

#define trampolines as an object library
add_library(quirk_trampolines OBJECT
    trampolines.cpp
)

#link the objects to pybind11 headers
target_link_libraries(quirk_trampolines PUBLIC pybind11::module)
target_link_libraries(quirk_trampolines PUBLIC pybind11::headers)

#include header-only files
target_include_directories(quirk_trampolines PUBLIC 
    ${CMAKE_SOURCE_DIR}/src/quirk_core/bindings
    ${CMAKE_SOURCE_DIR}/src/quirk_core/bindings/holders
    ${CMAKE_SOURCE_DIR}/src/quirk_core/tests/include
)

#set PIC
set_target_properties(quirk_trampolines PROPERTIES POSITION_INDEPENDENT_CODE ON)

