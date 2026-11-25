#Jacobi (diagonal) preconditioner
from ..preconditioner import Preconditioner
from ..preconditioner_registry import register_preconditioner 

@register_preconditioner("Jacobi")
class JacobiPreconditioner(Preconditioner):
    def __init__(self, A):
        super().__init__(A)
        self.name = "Jacobi preconditioner"

    def _apply(self, vec):
        diag = self.A.diagonal()
        recip = 1/diag 
        return vec*recip
