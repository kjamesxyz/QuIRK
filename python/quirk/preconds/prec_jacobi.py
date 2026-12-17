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
    def __init__(self, A, **kwargs):
        super().__init__(A)

    def _apply(self, vec):
        rtn = self._A.range().create_member()
        self._A._apply()
        
