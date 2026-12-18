from abc import abstractmethod
from .registry import register_preconditioner
class Preconditioner:
    '''
    Users will make subclasses of this to describe their custom preconditioners. 
    '''

    def __init__(self, name="Untitled Quirky Preconditioner", op=None, params=dict()):
        self._name = name
        self._op = op
        self._params = params

    def apply(self, A):
        return self._apply(A)

    @abstractmethod
    def _apply(self, A):
        pass


# Premade Preconditioners
@register_preconditioner("Identity")
class IdentityPreconditioner(Preconditioner):
    def _apply(self, A):
        return A
