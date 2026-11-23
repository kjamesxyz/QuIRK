# identity preconditioner
from ..preconditioner import Preconditioner 

class IdentityPreconditioner(Preconditioner):
    def __new__(cls, **kwargs):
        return super().__new__(cls)

    def __init__(self, n):
        super().__init__(name="Identity Preconditioner", dtype=float, shape=(n,n),**kwargs)

    def apply(self, vec, **kwargs):
        return vec 
