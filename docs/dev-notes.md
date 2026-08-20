# Notes for development

I will use this markdown file for taking notes on the workflow of development. I may use it to workshop ideas for next steps etc.

## Next Steps

I think I understand the workflow for bindings. Next up, I need to get down the workflow for trampolines. Once this is done, I will migrate the python functionality. 

## Workflow for Bindings

When making a new binding, employ the following steps:
1. Create a new cpp file under src/quirk_core/bindings for the method you want to bind. The naming convention is `bind<originalname>.cpp`. 
2. In this method, you must include each of the following.
    1. <pybind11/pybind11.h>
    2. The header file for the code you want to bind.
3. It is recommended to namespace pybdin11 as py, but we can set Sundance as a global namespace here. 
4. Create a void method for the functionality from the source code you want to bind. The naming convention here is `bind_<OriginalSourceFileName>`. 
    1. The method should take a reference to a python module.
    2. Use the appropriate pybind constructor. 
5. Add these new binding methods to `bindings.cpp`. 
6. Add the source code as a library in `quirk_core/bindings/CMakeLists.txt`. 

For an example of a class bindings, see `bindSundanceLinearProblem.cpp`.
