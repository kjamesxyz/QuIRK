#Jacobi (diagonal) preconditioner
from ..preconditioner import Preconditioner

class JacobiPreconditioner(Preconditioner):
    def __new__(cls, **kwargs):
        return super().__new__(cls)

    def __init__(self,A):
        super().__init__(name="Jacobi Preconditioner", dtype=float, shape=A.shpae, **kwargs)
        self._A = A

    def _apply_to(self, vec, **kwargs):
        diag = self.A.diagonal()
        recip = 1/diag 
        return vec*recip
