include(Catch)

add_executable(test_preconds test_preconds.cpp)

target_link_libraries(test_preconds 
    PRIVATE 
        quirk_lib
        ${Sundance_LIBRARIES}
        ${Sundance_TPL_LIBRARIES}
        pybind11::embed
        Catch2::Catch2WithMain
)

set_property(TARGET test_preconds APPEND PROPERTY BUILD_RPATH "$<TARGET_FILE_DIR:quirk_lib>")
set_property(TARGET test_preconds APPEND PROPERTY INSTALL_RPATH "$ORIGIN")
set_property(TARGET test_preconds APPEND PROPERTY ENVIRONMENT "PYTHONBUFFERED=1")

catch_discover_tests(test_preconds)

install(TARGETS test_preconds
    RUNTIME DESTINATION quirk
)
