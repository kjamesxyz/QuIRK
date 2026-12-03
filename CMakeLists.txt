#Generic cmake stuff
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_COMPILER ${Sundance_CXX_COMPILER})
set(CMAKE_C_COMPILER ${Sundance_C_COMPILER})


cmake_minimum_required(VERSION 3.18)
project(QuIRK LANGUAGES C CXX)


include(CTest)

#Configuring Sundance/Trilinos
set(TRILINOS_ROOT_DIR /home/kjames13/Code/TTUTrilinos/BUILDS/OPT) #USERS CHANGE THIS
include("${TRILINOS_ROOT_DIR}/lib/cmake/Sundance/SundanceConfig.cmake")

# #building list of Sundance libraries
# set(SUNDANCE_LIBS "")
# foreach(ITEM ${Sundance_LIBRARIES})
#     list(APPEND SUNDANCE_LIBS "-l${ITEM}")
# endforeach()
# foreach(ITEM ${Sundance_TPL_LIBRARIES})
#     list(APPEND SUNDANCE_LIBS "${ITEM}")
# endforeach()

# #removing leading/trailing whitespace
# set(CLEAN_SUNDANCE_LIBS "")
# foreach(lib IN LISTS SUNDANCE_LIBS)
#     string(STRIP "${lib}" lib)
#     list(APPEND CLEAN_SUNDANCE_LIBS "${lib}")
# endforeach()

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


# Grab all source code
file(GLOB_RECURSE lib_sources CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# Build a library for the source code
add_library(quirk_lib SHARED ${lib_sources})

target_include_directories(quirk_lib 
    PUBLIC 
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_directories(quirk_lib PRIVATE ${Sundance_LIBRARY_DIRS})

target_link_libraries(quirk_lib 
    PRIVATE 
        ${Sundance_LIBRARIES}
        ${Sundance_TPL_LIBRARIES}
        pybind11::pybind11
)

# Python linking requires position-independent code
set_target_properties(quirk_lib PROPERTIES 
    POSITION_INDEPENDENT_CODE ON
    CXX_VISIBILITY_PRESET default 
    VISIBILITY_INLINES_HIDDEN OFF 
)

# Grab all of the bindings
file(GLOB_RECURSE bind_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/bindings/*cpp")

# Build python extension
pybind11_add_module(_quirk MODULE ${bind_sources})

# Link python extension to source code
target_link_libraries(_quirk PRIVATE quirk_lib)

set_target_properties(_quirk PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/python/quirk"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/python/quirk"
)

# Grab all of the python code
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/python/quirk" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

# Pick up the example apps
add_executable(Heat2D apps/Heat2D.cpp)

target_link_directories(Heat2D PRIVATE ${Sundance_LIBRARY_DIRS})

target_link_libraries(Heat2D 
    PRIVATE 
        quirk_lib
        ${Sundance_LIBRARIES}
        ${Sundance_TPL_LIBRARIES}
        pybind11::embed
)

# Install everything
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/python/quirk" 
    DESTINATION quirk
    FILES_MATCHING PATTERN "*.py"
)

install(TARGETS _quirk
    LIBRARY DESTINATION quirk
    RUNTIME DESTINATION quirk
)

install(TARGETS quirk_lib
    LIBRARY DESTINATION quirk
    RUNTIME DESTINATION quirk
)

# target_link_options(Heat2D PRIVATE "LINKER:-t")


# # Library of for trampolines
# add_library(quirk_lib
#     src/tramp_apply.cpp
#     src/tramp_preconditioner.cpp
# )

# target_include_directories(quirk_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/quirk)

# target_link_libraries(quirk_lib 
#     PUBLIC 
#         pybind11::module
#         pybind11::headers
#         pybind11::embed
# )

# target_compile_definitions(quirk_lib PUBLIC PLUGIN_FEATURE=1)


# # Python submodule for bindings
# pybind11_add_module(_quirk
#     bindings/module.cpp  
    
#     bindings/bind_apply.cpp
#     bindings/bind_playa.cpp
#     # bindings/bind_py_linalg.cpp
#     bindings/bind_preconditioner.cpp
#     bindings/bind_tests.cpp

#     # src/tramp_linalg.cpp
#     src/tramp_apply.cpp
#     src/tramp_preconditioner.cpp
# )

# # Link everything to the source core
# target_link_libraries(_quirk 
#     PRIVATE 
#         ${CLEAN_SUNDANCE_LIBS}
#         pybind11::module
#         pybind11::headers
#         quirk_lib
# )

# # Compile the definitions
# target_compile_definitions(_quirk PRIVATE QUIRK_VERSION="${QUIRK_VERSION_TEXT}")


# add_executable(quirk_tests tests/cpp/test_preconds.cpp)
# target_link_libraries(quirk_tests 
#     PRIVATE 
#         ${CLEAN_SUNDANCE_LIBS}
#         pybind11::module
#         pybind11::headers
#         pybind11::embed
#         Catch2::Catch2WithMain
#         quirk_lib
# )

# add_test(NAME preconds COMMAND quirk_tests)

# # Install to python source 
# install(TARGETS _quirk DESTINATION QuIRK)

# add_executable(Heat2D apps/Heat2D.cpp)

# target_link_libraries(Heat2D 
#     PRIVATE 
#         ${CLEAN_SUNDANCE_LIBS}
#         quirk_lib
#         pybind11::module
#         pybind11::headers
#         pybind11::embed
# ) 

