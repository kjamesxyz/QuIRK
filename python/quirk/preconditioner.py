import quirk 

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

    def apply(self, A):
        return self._apply(A)

    @abstractmethod
    def _apply(self, A):
        pass


# Premade Preconditioners
@register_preconditioner("Identity")
class IdentityPreconditioner(Preconditioner):
    def __init__(self, op=None, params=dict(), **kwargs):
        super().__init__(name="Quirky Identity Preconditioner", op=op, params=params, **kwargs)
        
    def _apply(self, op, **kwargs):
        return op

@register_preconditioner("Jacobi")
class JacobiPreconditioner(Preconditioner):
    def __init__(self, op=None, params=dict(), **kwargs):
        super().__init__(name="Quirky Jacobi Preconditioner", op=op, params=params, **kwargs)

    def _apply(self, op, **kwargs):
        A = quirk.pyplaya.read_in(op)
        print("Type of A is: ",type(A))

        # diag = quirk.pyplaya.diagonal(op)
        # recip = quirk.pyplaya.reciprocal(diag)

