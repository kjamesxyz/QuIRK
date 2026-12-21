import quirk 

from abc import abstractmethod

import scipy.sparse as sp
import numpy as np 

class LinearOperator:
    '''
    This will be subclassed by users 
    '''
    def __init__(self, name="Untitled Quirky Linear Operator", op=None, **kwargs):
        self._name = name
        self._op = op

    def domain(self):
        return self._op.domain()

    def range(self):
        return self._op.range()

    def apply(self, A):
        return self._apply(A)

    @abstractmethod
    def _apply(self, A):
        pass 
