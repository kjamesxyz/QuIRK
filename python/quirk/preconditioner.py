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

    def apply(self, x):
        return self._apply(x)

    def _apply(self, x):
        rtn = x.domain().create_member()
        self._op.apply(x,rtn)
        return rtn

    # def apply(self, x):
    #     if type(self._op) == quirk.pyplaya._LinearOperator:
    #         rtn = x.copy()
    #         self._apply(x, rtn)
    #         return rtn

    # @abstractmethod
    # def _apply(self, vec, rtn):
    #     pass


# Premade Preconditioners
@register_preconditioner("Identity")
class IdentityPreconditioner(Preconditioner):
    def __init__(self, op=None, params=dict(), **kwargs):
        super().__init__(name="Quirky Identity Preconditioner", op=op, params=params, **kwargs)

@register_preconditioner("Jacobi")
class JacobiPreconditioner(Preconditioner):
    def __init__(self, op=None, params=dict(), **kwargs):
        super().__init__(name="Quirky Jacobi Preconditioner", op=op, params=params, **kwargs)

        if type(self._op) != quirk.pyplaya._LinearOperator:
            diag = self._op.diagonal()
            self._op = sp.diags(1/diag, format="csr")
            self._op = quirk.wrap_scipy_csr(self._op)

        
