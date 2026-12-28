from .. import pyplaya as qp
from ..registry import register_preconditioner

@register_preconditioner("Jacobi")
class JacobiPrecond:
    '''
    Applies one step of Jacobi smoothing as a preconditioner. 
    If D is the diagonal of A, then P^{-1} = D^{-1}.
    '''
    def __init__(self, A):
        P = qp.reciprocal(qp.diagonal(A))
        self.op = qp.diagonal_operator(P, A.range())

