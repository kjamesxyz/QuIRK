# Code for base linear algebra
from abc import ABC, abstractmethod

import scipy.sparse as sp
import scipy.sparse.linalg as spla 
import numpy as np 
import numpy.linalg as npla

from .utils import NamedObject
from .utils import default_iterative_solver_settings
import quirk

class LinearOperator:
    '''
    Useres will subclass this and describe their own apply() method.
    '''
    def __init__(self, name="Unnamed linear operator", op=None):
        self._op = op

    @property
    def _handle(self):
        return quirk.wrap_plop(self._op, self._op.domain(), self._op.range(), "apply")

    @classmethod
    def _from_plop(cls, plop):
        A = quirk.wrap_plop(plop, plop.domain(), plop.range(), "apply")
        return cls(name="Quirky LinearOperator wrapped from Playa.", op=A)

    def apply(self, vec):
        return self._apply(vec)
        # return self._apply(vec)

    @abstractmethod
    def _apply(self, vec):
        pass

    def __add__(self, other):
        plop = quirk._quirk.add_plops(self._handle,other._handle)
        return LinearOperator._from_plop(plop)


    
# class LinearOperator(NamedObject, ABC):
#     '''
#     Base class for all QuIRK LinearOperators
#     '''
#     def __new__(cls, name, dtype, shape, **kwargs):
#         return super(LinearOperator, cls).__new__(cls)

#     def __init__(self, name="Unnamed LinearOperator", dtype=None, shape=None, **kwargs):
#         super().__init__(name, **kwargs)
#         self.name = name 
#         self.dtype = dtype 
#         self.shape = shape 

#     @classmethod
#     def _from_handle(cls,plop):
#         return cls("Untitled plop", float, plop.shape)


#     # @classmethod
#     # def _from_handle(cls, plop):
#     #     return cls("Unnamed plop", "double", (plop.domain().dim(), plop.range.dim()))

#     def apply(self, vec):
#         return self._apply_to(vec)

#     @abstractmethod 
#     def _apply(self,vec):
#         '''
#         Each individual LinearOperator must define its own matvec
#         '''
#         pass

# class PlayaLinearOperator(LinearOperator):
#     def __new__(cls, plop, **kwargs):
#         return super(PlayaLinearOperator, cls).__new__(cls)

#     def __init__(self, plop, name="Unnamed LinearOperator from Playa", dtype=None, shape=None, **kwargs):
#         super().__init__(name, dtype, shape, **kwargs)
#         self._plop = plop

#     def _apply(self,vec):
#         return self._plop.apply(vec)

#     # def __add__(self, other_op):
#     #     sum_plop = _quirk.add_plops(self._plop, other_op._plop)
#     #     return PlayaLinearOperator(sum_plop)
