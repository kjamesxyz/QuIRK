#code for preconditioners
from abc import ABC, abstractmethod

import quirk
from .linalg import LinearOperator
from .preconditioner_registry import build_preconditioner

class Preconditioner: 
    '''
    Users will subclass this and describe their own apply() method. 
    '''

    def __init__(self, name="Unnamed preconditioner", A=None, params=dict()):
        self._name = name
        self._params = params
        self._A = A

    @property
    def _handle(self):
        return quirk._quirk.wrap_precond(self._A, self._A.domain(), self._A.range(), "apply")

    def apply(self, vec):
        return self._apply(vec)

    @abstractmethod
    def _apply(self, vec):
        pass 


# Build the preconditioner for a Playa LinearOperator (plop)
def get_precond_handle(name, plop, params=dict):
    A = quirk._quirk.wrap_plop(plop, plop.domain(), plop.range(), "apply")
    precond = build_preconditioner(name=name, A=A, params=params)

    if hasattr(precond, "_handle"):
        return precond._handle 

    if not callable(getattr(precond, "apply", None)):
        raise TypeError(
            f"The receipe for {name!r} returned {type(precond).__name__}, which has no apply() method."
        )

    return quirk.wrap_qlop(precond, A.domain(), A.range(), "apply")
