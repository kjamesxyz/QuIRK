import numpy as np
import quirk 
import scipy.sparse as sp

from abc import abstractmethod
from .registry import register_preconditioner
from .linear_operator import LinearOperator

class Preconditioner(LinearOperator):
    '''
    Users will make subclasses of this to describe their custom preconditioners. 
    '''

    def __init__(self, name="Untitled Quirky Preconditioner", op=None, params=dict(), **kwargs):
        super().__init__(name, op, **kwargs)
        self._params = params

        
