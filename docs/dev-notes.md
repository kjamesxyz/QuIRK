# Notes for development

I will use this markdown file for taking notes on the workflow of development. I may use it to workshop ideas for next steps etc.

## Next Steps

I have migrated python functionality. I realized in starting on trampolines that I would need to figure out Teuchos' RCP stuff. I got that done and have tested it. Next up, I need to get down the workflow for trampolines. I think a good place to begin is to allow python users to change the name of their Sundance linear solver.

## Workflow for Bindings

When making a new binding, employ the following steps:
1. Create a new cpp file under src/quirk_core/bindings for the method you want to bind. The naming convention is `bind<originalname>.cpp`. 
2. In this method, you must include each of the following.
    1. <pybind11/pybind11.h>
    2. The header file for the code you want to bind.
3. It is recommended to namespace pybind11 as py, but we can set Sundance as a global namespace here. 
4. Create a void method for the functionality from the source code you want to bind. The naming convention here is `bind_<OriginalSourceFileName>`. 
    1. The method should take a reference to a python module.
    2. Use the appropriate pybind constructor. 
5. Add these new binding methods to `bindings.cpp`. 
6. Add the source code as a library in `quirk_core/bindings/CMakeLists.txt`. 

For an example of a class bindings, see `bindSundanceLinearProblem.cpp`.

## Workflow for Testing C++ Code
If you want to build a test suite for C++ bindings, follow the procedure below. 
1. Make a new cpp file under `quirk/quirk_core/tests`. The naming convention is `test_<thing>.cpp`. 
2. If necessary, its corresponding header file goes under the subdirectory `include/`. 
3. The design pattern for these tests is to create a "class object" that incorporates all methods and objects you want to test. Then, add this as a member of the python module. See the `quirk_core/tests/test_rcp.cpp` for an example of this design pattern.
4. When your source and header are written, add them to the CMakeLists.txt at the quirk_core/tests level. The source files only should go into the `add_library` command in line 4. 
5. The actual python testing goes in the top-level directory `QuIRK/tests`. Use the naming conventions for `pytest` for all of these tests. See `test_rcp.py` for an example.  
