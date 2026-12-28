from .. import pyplaya as qp
from ..registry import register_preconditioner

@register_preconditioner("Identity")
class IdentityPrecond:
    '''
    Applies identity matrix as the preconditioner (doesn't really precondition).
    '''
    def __init__(self, A):
        ones = A.range().create_member()
        ones.set_to_constant(1.0)
        self.op = qp.diagonal_operator(ones, A.range())
