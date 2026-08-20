#quirk_core level CMake

# add_subdirectory(bindings)
# add_subdirectory(trampolines)


pybind11_add_module(quirk_core 
    bindings/bindings.cpp
)

target_include_directories(quirk_core PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/bindings
    ${CMAKE_CURRENT_SOURCE_DIR}/trampolines
)
