#code for preconditioners
from abc import ABC, abstractmethod

from . import _quirk
from .linalg import LinearOperator
from .preconditioner_registry import build

class Preconditioner: 
    '''
    Users will subclass this and describe their own apply() method. 
    '''

    def __init__(self, name="Unnamed preconditioner", A=None):
        self._A = A

    @property
    def _handle(self):
        return _quirk.wrapQuirkyLinearOperator(self, self._A.range(), self._A.domain(), "apply")

    def apply(self, vec):
        return self._apply(vec)

    @abstractmethod
    def _apply(self, vec):
        pass 


# Build the preconditioner for a Playa LinearOperator (plop)
def build_precond_handle(name, plop, params=None):
    A = LinearOperator._from_handle(plop)
    precond = build(name, A, **(params or {}))

    if hasattr(precond, "_handle"):
        return precond._handle 

    if not callable(getattr(precond, "apply", None)):
        raise TypeError(
            f"The receipe for {name!r} returned {type(precond).__name__}, which has no apply() method."
        )

    return _quirk.wrap_qlop(precond, A.domain(), A.range(), "apply")
