from .. import pyplaya as qp
from ..registry import register_preconditioner

@register_preconditioner("Jacobi")
class JacobiPrecond:
    def __init__(self, A):
        P = qp.reciprocal(qp.diagonal(A))
        self.op = qp.diagonal_operator(P, A.range())

