#CMAKELISTS FOR QUIRK_CORE

# # grab things from lib when appropriate
# add_executable(quirk_core_lib STATIC 
#     QuIRKLinearSolverBuilder.cpp
# )

# # include lib code in the project
# target_include_directories(quirk_core_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/lib)

# # link lib code with Sundance
# target_link_libraries(quirk_core_lib PUBLIC ${CLEAN_SUNDANCE_LIBS})


# grab source code
pybind11_add_module(quirk_core 
    bindings/bindings.cpp
    bindings/bindPlayaPreconditioner.cpp
)

# link to lib and pybind
# target_link_libraries(quirk_core PRIVATE quirk_core_lib)
target_link_libraries(quirk_core PRIVATE pybind11::module)
target_link_libraries(quirk_core PRIVATE pybind11::headers)
target_link_libraries(quirk_core PRIVATE quirk_lib)

set_target_properties(quirk_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
