#source for linsolvers submodule
from abc import ABC, abstractmethod 
from quirk.utils.interfaces import NamedObject
from quirk.utils.parameter_lists import add_parameter, add_parameter_list

import scipy.sparse as sp 
import scipy.sparse.linalg as spla
import numpy as np 
import numpy.linalg as npla
import xml.etree.ElementTree as ET


class SundanceLinearSolverFactory(NamedObject, ABC):
    '''
    This is meant to be an interface to assign parameters to linear solvers
    in preparation to generate XML files. All LinearSolvers must be constructed
    from a factory. Users may define their own subfactories to design classes
    for similar solver. '''
    def __init__(self, name='Untitled LinearSolverFactory', **kwargs):
        super().__init__(name, **kwargs)
        self.name = name 

    def __str__(self):
        return f'LinearSolverFactory: {self.name}.'

    def build_linear_solver(self, **kwargs):
        return self._build_linear_solver(**kwargs)

    @abstractmethod 
    def _build_linear_solver(self, **kwargs):
        '''
        Each LinearSolver factory must inherit instructions on how to build
        its solvers from its user-designed classes. Each of these children
        should provide a _solve method.
        '''
        pass 

class SundanceLinearSolver(ABC, NamedObject):
    '''
    Base class for all linear solvers
    '''

    def __init__(self, name='Untitled LinearSolver', **kwargs):
        super().__init__(name, **kwargs)
        self.name = name 

    def __str__(self):
        return f'LinearSolver: {self.name}'

    def get_parameter_list(self,**kwargs):
        return self._get_parameter_list(**kwargs)

    @abstractmethod 
    def _get_parameter_list(self,**kwargs):
        '''
        Each solver will need to specify how to design its own parameter list.
        '''
        pass 

    def export_parameter_list(self, path="untitled-linear-solver.xml"):
        print(f'Writing parameter list for {self.name} to {path}')
        plist = self.get_parameter_list()
        ET.indent(plist, space="  ")
        tree = ET.ElementTree(plist)
        tree.write(path, encoding="unicode", xml_declaration=False)


'''
Below this point are some built-in linear solvers 
with their corresponding factories
'''

class SundanceFGMRESSolver(SundanceLinearSolver):
    def __new__(cls, name="SundanceFGMRESSolver", maxiters=500, tol=1e-8):
        return super().__new__(cls)

    def __init__(self, name='SundanceFGMRESSolver', maxiters=500, tol=1e-8):
        super().__init__(name=name, maxiters=maxiters, tol=tol)
        self.name = name 
        self.maxiters = maxiters 
        self.tol = tol 

    def _get_parameter_list(self):
        plist = ET.Element("ParameterList")

        solver_branch = add_parameter_list(plist, "Linear Solver")
        add_parameter(solver_branch, name="Max Iterations", type="int", value=str(self.maxiters))
        add_parameter(solver_branch, name="Method", type="string", value="FGMRES")

        preconditioner_branch = add_parameter_list(solver_branch, "Preconditioner")
        add_parameter(preconditioner_branch, name="Type", type="string", value="ML")
        add_parameter(preconditioner_branch, name="Problem Type", type="string", value="SA")

        ml_settings_branch = add_parameter_list(preconditioner_branch, "ML Settings")
        add_parameter(ml_settings_branch, name="output", type="int", value="10")

        add_parameter(solver_branch, name="Tolerance", type="double", value=str(self.tol))
        add_parameter(solver_branch, name="Type", type="string", value="Aztec")

        return plist 

