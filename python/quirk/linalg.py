# Code for base linear algebra
from abc import ABC, abstractmethod

import scipy.sparse as sp
import scipy.sparse.linalg as spla 
import numpy as np 
import numpy.linalg as npla

from .utils import NamedObject
from .utils import default_iterative_solver_settings
import quirk
from quirk import _quirk

class LinearOperator:
    '''
    Useres will subclass this and describe their own apply() method.
    '''
    def __init__(self, name="Unnamed linear operator", op=None):
        self._op = op
        self.domain = self._op.domain
        self.range = self._op.range 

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

def matrix_from_scipy(S):
    '''
    Builds a _PlayaLinearOperator out of a scipy.sparse.csr_matrix
    '''
    S = sp.csr_matrix(S)

    # Scipy double-counts diagonal entries. This fixes that problem.
    S.sum_duplicates()
    # Setup a nice pattern
    S.sort_indices()

    # Scipy uses a 64-bit index for large matrices, but C++'s kernel reads 32-bit indices. 
    indptr = S.indptr.astype(np.int32, copy=False)
    indices = S.indices.astype(np.int32, copy=False)

    # All of the values for Playa::FVector<double> should be 64-bit
    data = S.data.astype(np.float64, copy=False)

    return _quirk.matrix_from_csr(S.shape[0], S.shape[1], indptr, indices, data)


