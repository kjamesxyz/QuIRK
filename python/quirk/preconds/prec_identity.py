# identity preconditioner
from ..preconditioner import Preconditioner 
from ..preconditioner_registry import register_preconditioner

@register_preconditioner("identity")
class IdentityPreconditioner(Preconditioner):
    def __new__(cls, n, **kwargs):
        return super().__new__(cls)

    def __init__(self, n, **kwargs):
        super().__init__(name="Identity Preconditioner", dtype=float, shape=(n,n),**kwargs)

    def _apply_to(self, vec, **kwargs):
        return vec 
