add_executable(cpp_examples Heat2D.cpp)

target_link_libraries(cpp_examples PRIVATE QuIRK) 
target_link_libraries(cpp_examples PRIVATE pybind11::module)
