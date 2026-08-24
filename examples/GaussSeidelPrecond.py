import quirk.linalg.linops as qlops
import numpy as np
from copy import deepcopy

# we need to build the linear operator for P = L + D 
# this is a pseudocode considering this implementation doesn't yet exist. 

class GaussSeidelPrecond(qlops.LinearOperator):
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
    