#CMAKE FOR TRAMPOLINES DIRECTORY

#define trampolines as an object library
add_library(quirk_trampolines OBJECT trampolines.cpp)
#link the objects to pybind11 headers
target_link_libraries(quirk_trampolines PRIVATE pybind11::headers)
#set PIC
set_target_properties(quirk_trampolines PROPERTIES POSITION_INDEPENDENT_CODE ON)

