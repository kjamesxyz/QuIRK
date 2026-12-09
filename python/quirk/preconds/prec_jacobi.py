#Jacobi (diagonal) preconditioner
import numpy as np
import xml.etree.ElementTree as ET 

from ..preconditioner import *
from ..preconditioner_registry import register_preconditioner, register_preconditioner_factory
from ..parameter_list import * 

@register_preconditioner_factory("Jacobi")
def build_JacobiPreconditionerFactory(A):
    return JacobiPreconditioner(A)

@register_preconditioner("Jacobi")
class JacobiPreconditioner(Preconditioner):
    def __init__(self, A):
        super().__init__(A)
        self._rtn = A.range().create_member()

    def _apply(self, vec):
        A = self._A 
        rtn = self._rtn 

        y.copy_from(x)
