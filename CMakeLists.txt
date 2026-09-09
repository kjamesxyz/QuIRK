#TOP-LEVEL CMAKELISTS

#Generic cmake stuff
cmake_minimum_required(VERSION 3.18)
project(quirk_core LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

#grabbing quirk cpp source
add_subdirectory(src/quirk_core)

#Options for building tests
option(QUIRK_BUILD_SUNDANCE_EXECS "Build Sundance codes?" OFF)
if(QUIRK_BUILD_SUNDANCE_EXECS)
    add_subdirectory(examples/cpp)
endif()

option(QUIRK_BUILD_CPP_TESTS "Build C++ test suite?" OFF)
if(QUIRK_BUILD_CPP_TESTS)
    enable_testing()    
    add_subdirectory(tests/cpp)
endif()

#linking sundance to this target
target_link_libraries(quirk_core PRIVATE ${CLEAN_SUNDANCE_LIBS})
target_link_libraries(quirk_core PUBLIC pybind11::module)
target_link_libraries(quirk_core PUBLIC pybind11::headers)

#install
install(TARGETS quirk_core DESTINATION .)
install(TARGETS HelloSundance DESTINATION examples)
