#CMAKE FOR C++ EXAMPLES

#get pybind11
find_package(pybind11 REQUIRED)

#collect all executables
add_executable(HelloSundance HelloSundance.cpp)
add_executable(HelloQuIRK HelloQuIRK.cpp)

#linking to ... 
target_link_libraries(HelloSundance PRIVATE 
    # quirk_core_lib          # QuIRK
    pybind11::headers
    pybind11::embed         # allows for python imports in C++
    ${CLEAN_SUNDANCE_LIBS}  # Sundance
)

#linking to ... 
target_link_libraries(HelloQuIRK PRIVATE 
    # quirk_core_lib          # QuIRK
    pybind11::headers
    pybind11::embed         # allows for python imports in C++
    ${CLEAN_SUNDANCE_LIBS}  # Sundance
)


