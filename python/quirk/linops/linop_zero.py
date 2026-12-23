from ..linalg import LinearOperator

import scipy.sparse as sp



class ZeroOperator(LinearOperator):
    '''
    Does nothing (better than anyone)
    '''
    def __new__(cls,**kwargs):
        return super(LinearOperator, cls).__new__(cls)

    def __init__(self, name="Zero Operator", dtype=float, shape=None, **kwargs):
        super().__init__(name,**kwargs)
        self.name = name 
        self.dtype = dtype
        self.shape = shape 

    def _apply_to(self, vec):
        return sp.csr_matrix(vec.shape)
