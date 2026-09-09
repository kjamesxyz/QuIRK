#CMAKE FOR FULL QUIRK_CPP_TESTS TARGET

#test suite manager
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git 
    GIT_TAG v3.5.0
)
FetchContent_MakeAvailable(Catch2)

#include all of the tests 
add_executable(quirk_cpp_tests test_precond_call.cpp)

#link to quirk and Catch2
target_link_libraries(quirk_cpp_tests PRIVATE
    # quirk_core_lib 
    Catch2::Catch2WithMain
)

#register with ctest
include(Catch)
catch_discover_tests(quirk_cpp_tests)


# #define bindings as an object library
# add_library(quirk_cpp_tests OBJECT 
#     test_precond_call.cpp
# )

# #link the objects to pybind11 headers
# target_link_libraries(quirk_cpp_tests PUBLIC pybind11::module)
# target_link_libraries(quirk_cpp_tests PUBLIC pybind11::headers)

# #include header-only files
# target_include_directories(quirk_cpp_tests PUBLIC 
#     ${CMAKE_SOURCE_DIR}/src/quirk_core/bindings  
#     ${CMAKE_SOURCE_DIR}/src/quirk_core/bindings/holders
#     ${CMAKE_SOURCE_DIR}/src/quirk_core/trampolines/
# )

# #set PIC
# set_target_properties(quirk_cpp_tests PROPERTIES POSITION_INDEPENDENT_CODE ON)
