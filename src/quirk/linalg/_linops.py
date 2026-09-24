#source for linops submodule
from abc import ABC, abstractmethod 
from quirk.utils.interfaces import NamedObject
from quirk.utils.parameter_lists import add_parameter, add_parameter_list

import scipy.sparse as sp 
import scipy.sparse.linalg as spla
import numpy as np 
import numpy.linalg as npla
import xml.etree.ElementTree as ET



#Let's try my own 
class LinearOperator(NamedObject, ABC):
    '''
    Base class for all linear operators
    '''
    
    def __init__(self,name="Untitled LinearOperator", dtype=None, shape=None, **kwargs):
        super().__init__(name,**kwargs)
        self.name = name
        self.dtype = dtype
        self.shape = shape

    def __str__(self):
        return f'LinearOperator: {self.name}'

    def matvec(self,vec):
        return self._matvec(vec)

    @abstractmethod
    def _matvec(self,vec):
        '''
        LinearOperators must have a matvec method.
        I likely need to add other options here (like matmats), but cross that bridge. 
        Whatever math these need to do should be described by the children.
        '''
        pass 


    

class WrappedLinearOperator(LinearOperator):
    '''
    Used to rewrite another LinearOperator as a QuIRKy linear operator
    '''
    def __new__(cls,*args,**kwargs):
        return super(WrappedLinearOperator,cls).__new__(cls)
    
    def __init__(self, op, name="Wrapped LinOp", dtype=None, shape=None, **kwargs):
        super().__init__(name, dtype, shape, **kwargs)
        self.dtype = dtype 
        self.shape = shape 
        self._op = op 

    def __str__(self):
        return f'An QuIRKy version of {type(self._op)}'
    
    def _matvec(self,vec):
        return self._op.__matmul__(vec)
    
class ZeroOperator(LinearOperator):
    '''
    This guy does nothing (better than anyone)
    '''
    def __init__(self, name="ZeroOp", dtype=float, shape=None, **kwargs):
        super().__init__(name, dtype, shape, **kwargs)

    def _matvec(self, vec):
        return np.zeros(vec.shape)
    
class IdentityOperator(LinearOperator):
    '''
    This guys also does nothing (this isn't a pun this time)
    '''
    def __init__(self, name="IdentityOp", dtype=None, shape=None, **kwargs):
        super().__init__(name, dtype, shape, **kwargs)
    
    def _matvec(self,vec):
        return vec

def aslinearoperator(A, name="SomeLinOp"):
    '''
    User-level method to change data types into QuIRK data types. 
    I'm not actually sure if this will be a thing that users will need to use,
    But I can imagine I could use it later!
    '''
    if isinstance(A, LinearOperator):
        return A 

    elif isinstance(A, spla.LinearOperator) or isinstance(A, sp.spmatrix) or isinstance(A,sp.sparray) or isinstance(A, np.ndarray) or isinstance(A,np.matrix):
        return WrappedLinearOperator(op=A, name=name, dtype = A.dtype, shape=A.shape);
    
    else:
        raise Exception(f"{A} has type {type(A)}, which cannot be formatted as a LinearOperator.")
