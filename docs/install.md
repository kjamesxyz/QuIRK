# Install Instructions

Use the steps below to install QuIRK on your machine. 

1. Clone the github.
2. Inside the repository, create a python virtual environment using `python3 -m venv <your_venv_name>`. 
3. Add your virtual environment to the `.gitignore`. 
4. Activate your virtual environment by using the command `source <path_to_your_venv_dir>/bin/activate`. 
5. Set line 11 of the top-most CMakeLists.txt file to be the directory to your build of Trilinos. 
6. Navigate to the QuIRK directory in your terminal, then use the command `python -m pip install -e . --no-build-isolation` to build for development. 
