# Code for base linear algebra
from abc import ABC, abstractmethod

import scipy.sparse as sp
import scipy.sparse.linalg as spla 
import numpy as np 
import numpy.linalg as npla

from .utils import NamedObject
from .utils import default_iterative_solver_settings

class LinearOperator(NamedObject, ABC):
    '''
    Base class for all QuIRK LinearOperators
    '''
    def __new__(cls, **kwargs):
        return super(LinearOperator, cls).__new__(cls)

    def __init__(self, name="Unnamed LinearOperator", dtype=None, shape=None, **kwargs):
        super().__init__(name, **kwargs)
        self.name = name 
        self.dtype = dtype 
        self.shape = shape 

    # def __add__(self, other_op):
    #     A = self._handle 
    #     B = other_op._handle 

    def apply_to(self,vec):
        return self._apply_to(vec)

    @abstractmethod 
    def _apply_to(self,vec):
        '''
        Each individual LinearOperator must define its own matvec
        '''
        pass

class PlayaLinearOperator(LinearOperator):
    def __new__(cls, plop, **kwargs):
        return super(PlayaLinearOperator, cls).__new__(cls)

    def __init__(self, plop, name="Unnamed LinearOperator from Playa", dtype=None, shape=None, **kwargs):
        super().__init__(name, dtype, shape, **kwargs)
        self._plop = plop

    def _apply_to(self,vec):
        return self._plop.apply()

    def __add__(self, other_op):
        sum_plop = add_plops(self._plop, other_op._plop)
        return PlayaLinearOperator(sum_plop)
        
        

# class LinearSolver(NamedObject, ABC):
#     '''
#     Base class for all QuIRK LinearOperators
#     '''
#     def __new__(cls, **kwargs):
#         return super(LinearSolver, cls).__new__(cls)

#     def __init__(self, name="Unnamed LinearSolver", **kwargs):
#         super().__init__(name, **kwargs)
#         self.name = name 

#     def solve(self, A, b, P=None):
#         self._solve(A,b,P)

#     @abstractmethod
#     def _solve(self, A, b, P=None):
#         '''
#         Each solver describes how to solve
#         '''
#         pass 

# class IterativeSolver(NamedObject):
#     '''
#     Base class for any iterative solver
#     '''
#     def __init__(self, settings=default_iterative_solver_settings(), name="Unnamed Iterative Solver", **kwargs):
#         super().__init__(name, **kwargs)
#         self.name = name
#         self._settings = settings

#         self._maxiters = settings["maxiters"]
#         self._tol = settings["tol"]
#         self._show_iters = settings["show_iters"]
#         self._show_summary = settings["show_summary"]
#         self._report_interval = settings["report_interval"]

#     def settings(self):
#         return self._settings

# class IterativeLinearSolver(IterativeSolver, LinearSolver):
#     '''
#     Base class for all iterative linear solvers
#     '''
#     def __init__(self, settings=default_iterative_solver_settings, name="Unnamed IterativeLinearSolver",**kwargs):
#         super(LinearSolver).__init__(name,**kwargs)
#         super(IterativeSolver).__init__(settings,name)

#     def _solver(self, A, b, P):
#         return 0 #come back to this
