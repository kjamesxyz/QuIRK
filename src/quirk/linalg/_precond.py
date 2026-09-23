import scipy.sparse.linalg as spla 
import scipy.sparse as sp 
import numpy as np 

from abc import ABC, abstractmethod

from .linalg import LinearOperator
from ..utils.interfaces import NamedObject
from ..utils.parameter_lists import *

class PreconditionerFactory(NamedObject, ABC):
    '''
    This is mean to be an interface to assign parameters to preconditioners
    in preparation to generate XML files. All preconditioners must be constructed 
    from a factory. Users may define their own subfactories to design classes 
    of similar preconditioners.
    '''
    def __init__(self, name="An unnamed preconditioner factory.", **kwargs):
        super().__init__(name,**kwargs)
        self.name = name 

    def __str__(self): 
        return f'Preconditioner factory {self.name}.'

    def build_preconditioner(self, **kwargs):
        return self._build_preconditioner(self,**kwargs)

    @abstractmethod
    def _build_preconditioner(self,**kwargs):
        '''
        Each preconditioner factory must inherit instructions on how to build itself
        from its user-designed classes. Each of these children should provide _matvecs and
        the dtype and shape of its members.
        '''
        pass

    '''
    DEV-NOTES: I feel like I should set up the preconditioners to carry the information 
    necessary for building their own parameter lists. I'm not sure if that should happen
    at the factory level (I'm leaning toward it should). I also don't know if I should be 
    making a write-out method instead of a build method, or if both are necessary yet. 
    To answer these questions, I think i need to redesign the vision of a user-level code.
    '''

class Preconditioner(LinearOperator):
    def __new__(cls, **kwargs):
        return super().__new__(cls)

    def __init__(self, name="Some Preconditioner", dtype=None, shape=None, **kwargs):
        super().__init__(name, dtype, shape, **kwargs)

    def get_parameter_list(self):
        preconditioner = ET.Element("Preconditioner")
        add_parameter(preconditioner, name="Type", type="string", value="QuIRK")
        return preconditioner 
    

'''
Below this point are some built-in preconditioners with their
corresponding factories
'''
class GaussSeidelPreconditionerFactory(PreconditionerFactory):
    def __new__(cls, **kwargs):
        return super().__new__(cls)

    def __init__(self, name="Gauss-Seidel preconditioner"):
        super().__init__(name=name)

    def _build_preconditioner(self, A):
        '''Creates the a Gauss-Seidel preconditioner based on LinearOperator A'''
        rtn = GaussSeidelPreconditioner(A)
        return rtn 

class GaussSeidelPreconditioner(Preconditioner):
    def __new__(cls, A, **kwargs):
        return super().__new__(cls) 

    def __init__(self, A):
        super().__init__(shape=A.shape, dtype=A.dtype)
        self._A = A
        self._n = A.shape[0]

    def _matvec(self, vec):
        rtn = np.zeros_like(vec)
        for i in range(self._n):
            for j in range(self._n):
                if j <= i:
                    rtn[i] += self._A[i,j]*vec[j]
        return rtn 

        




