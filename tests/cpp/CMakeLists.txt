#CMAKE FOR C++ TESTS

add_library(quirk_core OBJECT 
    test_rcp.cpp
)

target_include_directories(quirk_core PUBLIC 
    ${CMAKE_SOURCE_DIR}/src/quirk_core/bindings/holders
)

target_link_libraries(quirk_core PUBLIC pybind11::headers)

set_target_properties(quirk_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
