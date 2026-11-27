#Generic cmake stuff
cmake_minimum_required(VERSION 3.18)
project(quirk LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)

#Configuring Sundance/Trilinos
set(TRILINOS_ROOT_DIR /home/kjames13/Code/TTUTrilinos/BUILDS/OPT) #USERS CHANGE THIS
include("${TRILINOS_ROOT_DIR}/lib/cmake/Sundance/SundanceConfig.cmake")

set(CMAKE_CXX_COMPILER ${Sundance_CXX_COMPILER})
set(CMAKE_C_COMPILER ${Sundance_C_COMPILER})

#building list of Sundance libraries
set(SUNDANCE_LIBS "")
foreach(ITEM ${Sundance_LIBRARIES})
    list(APPEND SUNDANCE_LIBS "-l${ITEM}")
endforeach()
foreach(ITEM ${Sundance_TPL_LIBRARIES})
    list(APPEND SUNDANCE_LIBS "${ITEM}")
endforeach()

#removing leading/trailing whitespace
set(CLEAN_SUNDANCE_LIBS "")
foreach(lib IN LISTS SUNDANCE_LIBS)
    string(STRIP "${lib}" lib)
    list(APPEND CLEAN_SUNDANCE_LIBS "${lib}")
endforeach()

set(BUILD_SHARED_LIBS ${Sundance_BUILD_SHARED_LIBS})

include_directories( ${Sundance_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/include)
link_directories( ${Sundance_LIBRARY_DIRS} ${CMAKE_SOURCE_DIR}/src) #if you can believe it, even more linking

# Get further information from Sundance
set(MPI_ENABLED ${TPL_ENABLE_MPI})
set(SEACAS_ENABLED ${Sundance_ENABLE_SEACAS})

# Pathing magic to get CMake to add directories for everything I've linked to.
set(CMAKE_SKIP_BUILD_RPATH FALSE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH FALSE)
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

set(CMAKE_INSTALL_RPATH "${Sundance_LIBRARY_DIRS}")

#Import pybind11
# cmake_policy(SET CMP0148 OLD)
find_package(pybind11 CONFIG REQUIRED)
find_package(Python REQUIRED COMPONENTS Development)

find_package(Catch2 3 REQUIRED)

# Get project info from scikit
if(DEFINED SKBUILD_PROJECT_VERSION)
    set(QUIRK_VERSION_TEXT "${SKBUILD_PROJECT_VERSION}")
else()
    set(QUIRK_VERSION_TEXT "0.0.0-dev")
endif()

add_library(quirk_lib 
    src/py_preconditioner.cpp
    src/py_operations.cpp
)
target_include_directories(quirk_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(quirk_lib PUBLIC pybind11::module)
target_link_libraries(quirk_lib PUBLIC pybind11::headers)
target_link_libraries(quirk_lib PUBLIC pybind11::embed)
target_compile_definitions(quirk_lib PUBLIC PLUGIN_FEATURE=1)



include_directories(include/quirk)

# Assemble the python module
pybind11_add_module(_quirk
    bindings/module.cpp  
    
    bindings/bind_playa.cpp
    bindings/bind_py_linalg.cpp
    bindings/bind_py_operations.cpp
    bindings/bind_py_preconditioner.cpp
    bindings/bind_tests.cpp

    src/py_linalg.cpp
    src/py_operations.cpp
    src/py_preconditioner.cpp
)

# Link everything to the source core
target_link_libraries(_quirk PRIVATE ${CLEAN_SUNDANCE_LIBS})
target_link_libraries(_quirk PRIVATE pybind11::module)
target_link_libraries(_quirk PRIVATE pybind11::headers)
target_link_libraries(_quirk PRIVATE quirk_lib)


# Compile the definitions
target_compile_definitions(_quirk PRIVATE QUIRK_VERSION="${QUIRK_VERSION_TEXT}")


add_executable(quirk_tests tests/cpp/test_preconds.cpp)
target_link_libraries(quirk_tests PRIVATE ${CLEAN_SUNDANCE_LIBS})
target_link_libraries(quirk_tests PRIVATE pybind11::module)
target_link_libraries(quirk_tests PRIVATE pybind11::headers)
target_link_libraries(quirk_tests PRIVATE pybind11::embed)
target_link_libraries(quirk_tests PRIVATE Catch2::Catch2WithMain)
target_link_libraries(quirk_tests PRIVATE quirk_lib)

add_test(NAME preconds COMMAND quirk_tests)

# Install to python source 
install(TARGETS _quirk DESTINATION quirk)
