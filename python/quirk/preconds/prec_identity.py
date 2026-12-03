# identity preconditioner
from ..preconditioner import Preconditioner 
from ..preconditioner_registry import register_preconditioner, register_preconditioner_factory

@register_preconditioner_factory("identity")
def build_IdentityPreconditioner():
    return IdentityPreconditioner()

@register_preconditioner("identity")
class IdentityPreconditioner(Preconditioner):
    def _apply(self, vec):
        return vec
