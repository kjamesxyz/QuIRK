#LIB-LEVEL CMAKELISTS

#defining library target
add_library(quirk_lib STATIC 
    QuIRKLinearSolverBuilder.cpp
)

target_include_directories(quirk_lib PUBLIC include)

target_link_libraries(quirk_lib PRIVATE pybind11::module)
target_link_libraries(quirk_lib PRIVATE pybind11::headers)
