#TOP-LEVEL CMAKELISTS

#Generic cmake stuff
cmake_minimum_required(VERSION 3.18)
project(quirk_core LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Configuring Sundance/Trilinos
set(TRILINOS_ROOT_DIR /home/kjames13/Code/TTUTrilinos/BUILDS/OPT)
include("${TRILINOS_ROOT_DIR}/lib/cmake/Sundance/SundanceConfig.cmake")

set(CMAKE_CXX_COMPILER ${Sundance_CXX_COMPILER})
set(CMAKE_C_COMPILER ${Sundance_C_COMPILER})

set(CLEAN_SUNDANCE_LIBS "")
foreach(ITEM ${Sundance_LIBRARIES})
    set(CLEAN_SUNDANCE_LIBS "${SUNDANCE_LIBS} -L${ITEM}")
endforeach()
foreach(lib IN LISTS SUNDANCE_LIBS)
    string(STRIP "${lib}" lib)
    # list(APPEND CLEAN_SUNDANCE_LIBS "${lib}")
endforeach()
foreach(ITEM ${Sundance_TPL_LIBRARIES})
    set(APPEND CLEAN_SUNDANCE_LIBS "${SUNDANCE_LIBS} ${ITEM}")
endforeach()

set(BUILD_SHARED_LIBS ${Sundance_BUILD_SHARED_LIBS})

# set(CLEAN_SUNDANCE_LIBS "") #cleaning lib list


# set(CMAKE_EXE_LINKER_FLAGS ${Sundance_EXTRA_LD_FLAGS}) #linking
# set(CMAKE_SHARED_LINKER_FLAGS ${Sundance_EXTRA_LD_FLAGS}) #more linking

include_directories( ${Sundance_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/include)
link_directories( ${Sundance_LIBRARY_DIRS} ${CMAKE_SOURCE_DIR}/src) #if you can believe it, even more linking

# Get further information from Sundance
set(MPI_ENABLED ${TPL_ENABLE_MPI})
set(SEACAS_ENABLED ${Sundance_ENABLE_SEACAS})


#Import pybind11
cmake_policy(SET CMP0148 OLD)
find_package(pybind11 CONFIG REQUIRED)
find_package(Python REQUIRED COMPONENTS Development)


#grabbing quirk cpp source
add_subdirectory(src/quirk_core)

#linking sundance to this project
target_link_libraries(quirk_core PRIVATE ${CLEAN_SUNDANCE_LIBS})

#install
install(TARGETS quirk_core DESTINATION .)
