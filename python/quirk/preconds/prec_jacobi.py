from .. import pyplaya as qp
from ..registry import register_preconditioner

@register_preconditioner("Jacobi")
class JacobiPrecond:
    def __init__(self, A):
        P = qp.reciprocal(qp.diagonal(A))
        self.op = qp.diagonal_operator(P, A.range())



# #Jacobi (diagonal) preconditioner
# import numpy as np
# import xml.etree.ElementTree as ET 

# from ..preconditioner import *
# from ..preconditioner_registry import register_preconditioner, register_preconditioner_factory
# from ..parameter_list import * 

# from quirk import _quirk


# @register_preconditioner_factory("Jacobi")
# def build_JacobiPreconditioner(op, **kwargs):
#     return JacobiPreconditioner(op)

# @register_preconditioner("Jacobi")
# class JacobiPreconditioner(Preconditioner):
#     def __init__(self, op, **kwargs):
#         print(_quirk.cpp_type(op))
#         J = _quirk.diagonal(op)
#         # J = _quirk.reciprocal(J)
#         super().__init__(name="Quirky Jacobi Preconditioner", op=J)

#     def _apply(self, vec):
#         return self._op.apply(vec)
