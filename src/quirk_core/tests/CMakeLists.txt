#CMAKE FOR BINDINGS DIRECTORY

#define bindings as an object library
add_library(quirk_tests OBJECT 
    test_rcp.cpp
)
#link the objects to pybind11 headers
target_link_libraries(quirk_tests PUBLIC pybind11::module)
target_link_libraries(quirk_tests PUBLIC pybind11::headers)

#include header-only files
target_include_directories(quirk_tests PUBLIC 
    ${CMAKE_SOURCE_DIR}/src/quirk_core/bindings/holders
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

#set PIC
set_target_properties(quirk_tests PROPERTIES POSITION_INDEPENDENT_CODE ON)
