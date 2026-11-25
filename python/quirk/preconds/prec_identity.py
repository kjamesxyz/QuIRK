# identity preconditioner
from ..preconditioner import Preconditioner 
from ..preconditioner_registry import register_preconditioner

@register_preconditioner("identity")
class IdentityPreconditioner(Preconditioner):
    def _apply(self, vec):
        return vec
