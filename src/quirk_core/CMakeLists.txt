#CMAKE FOR FULL QUIRK_CORE TARGET
#Designed to be an assembly point with no inherent source code of its own

#add in other targets
pybind11_add_module(quirk_core 
    $<TARGET_OBJECTS:quirk_bindings>
    $<TARGET_OBJECTS:quirk_tests>
    $<TARGET_OBJECTS:quirk_trampolines>
)

target_link_libraries(quirk_core PRIVATE pybind11::module)
target_link_libraries(quirk_core PRIVATE pybind11::headers)

#builds subdirs into target
target_include_directories(quirk_core PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/bindings
    ${CMAKE_CURRENT_SOURCE_DIR}/tests
    ${CMAKE_CURRENT_SOURCE_DIR}/trampolines
)

#connects to subdirs
add_subdirectory(bindings)
add_subdirectory(tests)
add_subdirectory(trampolines)
