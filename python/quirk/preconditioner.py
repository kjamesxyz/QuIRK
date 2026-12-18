#code for preconditioners
from abc import abstractmethod
import xml.etree.ElementTree as ET 

import quirk
from .linalg import LinearOperator
from .preconditioner_registry import build_preconditioner
from .parameter_list import *

class Preconditioner: 
    '''
    Users will subclass this and describe their own apply() method. 
    '''

    def __init__(self, name="Unnamed preconditioner", op=None, params=dict()):
        self._name = name
        self._params = params
        self._op = op
        self.domain = self._op.domain()
        self.range = self._op.range()

    @property
    def _handle(self):
        return quirk._quirk.wrap_precond(self._op, self.domain, self.range(), "apply")
    
    def get_parameter_list(self):
        return _get_parameter_list()

    @abstractmethod
    def _get_parameter_list(self):
        pass 

    def apply(self, vec, **kwargs):
        return self._apply(vec, **kwargs)

    @abstractmethod
    def _apply(self, vec, **kwargs):
        pass 


# Build the preconditioner for a Playa LinearOperator (plop)
def build_precond_from_handle(name, plop, params=dict):
    A = LinearOperator._from_plop(plop)
    precond = build_preconditioner(name=name, A=A, params=params)

    if hasattr(precond, "_handle"):
        return precond._handle 

    if not callable(getattr(precond, "apply", None)):
        raise TypeError(
            f"The receipe for {name!r} returned {type(precond).__name__}, which has no apply() method."
        )

    return quirk.wrap_plop(precond, plop.domain(), plop.range(), "apply")
