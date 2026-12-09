#Jacobi (diagonal) preconditioner
import numpy as np
import xml.etree.ElementTree as ET 

from ..preconditioner import *
from ..preconditioner_registry import register_preconditioner, register_preconditioner_factory
from ..parameter_list import * 

@register_preconditioner_factory("Jacobi")
def build_JacobiPreconditioner(A):
    return JacobiPreconditioner(A)

@register_preconditioner("Jacobi")
class JacobiPreconditioner(Preconditioner):

    def __init__(self, A, params):
         super().__init__(name="Jacobi Preconditioner",A=A,params=params)

    def _apply(self, vec):
        print("Testing")
        # recip = self._A.matrix[0]
        return vec

    def _get_parameter_list(self):
            plist = ET.Element("Preconditioner")
            add_parameter(plist, name="Type", type="string", value="QuIRK")
            return plist 

