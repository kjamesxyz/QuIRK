#Generic cmake stuff
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_COMPILER ${Sundance_CXX_COMPILER})
set(CMAKE_C_COMPILER ${Sundance_C_COMPILER})


cmake_minimum_required(VERSION 3.18)
project(QuIRK LANGUAGES C CXX)


include(CTest)
enable_testing()

#Configuring Sundance/Trilinos
set(TRILINOS_ROOT_DIR /home/kjames13/Code/TTUTrilinos/BUILDS/OPT) #USERS CHANGE THIS
include("${TRILINOS_ROOT_DIR}/lib/cmake/Sundance/SundanceConfig.cmake")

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


add_library(pybind_detailed_errors INTERFACE)
target_compile_definitions(pybind_detailed_errors INTERFACE PYBIND11_DETAILED_ERROR_MESSAGES)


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
        pybind_detailed_errors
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
file(GLOB_RECURSE bind_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/bindings/*.cpp")
message(STATUS "Sources found:\n ${bind_sources}")
# Build python extension
pybind11_add_module(pyplaya MODULE ${bind_sources})


set_target_properties(pyplaya PROPERTIES
    INSTALL_RPATH "$ORIGIN"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/python/quirk"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/python/quirk"
)

# Link python extension to source code
target_link_libraries(pyplaya 
    PRIVATE 
        pybind_detailed_errors
        quirk_lib
)


# Grab all of the python code
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/python/quirk" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")




# Pick up the example apps
add_executable(Heat2D apps/Heat2D.cpp)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/apps/belos-ifpack.xml
    ${CMAKE_CURRENT_BINARY_DIR}/belos-ifpack.xml
    COPYONLY
    FILE_PERMISSIONS
        OWNER_READ OWNER_WRITE OWNER_EXECUTE
        GROUP_READ GROUP_EXECUTE
        WORLD_READ WORLD_EXECUTE
)

target_link_directories(Heat2D PRIVATE ${Sundance_LIBRARY_DIRS})

target_link_libraries(Heat2D 
    PRIVATE 
        pybind_detailed_errors
        quirk_lib
        ${Sundance_LIBRARIES}
        ${Sundance_TPL_LIBRARIES}
        pybind11::embed
)

add_executable(test_conversions tests/cpp/test_conversions.cpp)

target_link_libraries(test_conversions
    PRIVATE
        quirk_lib
        Catch2::Catch2
        ${Sundance_LIBRARIES}
        ${Sundance_TPL_LIBRARIES}
        pybind11::embed
)

target_include_directories(test_conversions PRIVATE ${Sundance_INCLUDE_DIRS})

target_compile_definitions(test_conversions PRIVATE QUIRK_SITE_PACKAGES="${Python_SITELIB}")

add_test(NAME conversions_cpp COMMAND test_conversions)

# Install everything
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/python/quirk" 
    DESTINATION quirk
    FILES_MATCHING PATTERN "*.py"
)

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/tests/python"
    DESTINATION quirk
    FILES_MATCHING PATTERN "*.py"
)

install(TARGETS pyplaya
    LIBRARY DESTINATION quirk
    RUNTIME DESTINATION quirk
)

install(TARGETS quirk_lib
    LIBRARY DESTINATION quirk
    RUNTIME DESTINATION quirk
)
