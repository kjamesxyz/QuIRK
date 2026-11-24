#code for preconditioners
from abc import ABC, abstractmethod

from .linalg import LinearOperator

from .utils import NamedObject

class PreconditionerFactory(NamedObject, ABC):
    def __init__(self, name="Untitled Preconditioner Factory", **kwargs):
        super().__init(name, **kwargs)
        self.name = name 

class Preconditioner(LinearOperator):
    def __new__(cls, name="Untitled Preconditioner", dtype=None, shape=None, **kwargs):
        return super().__new__(cls)

    def __init__(self, name="Untitled Preconditioner", dtype=None, shape=None, **kwargs):
        super().__init__(name, dtype, shape, **kwargs)

    @classmethod
    def as_precond(cls, A, name="Untitled Preconditioner"):
        dtype = A.dtype
        shape = A.shape
        return cls(name, dtype, shape)

    def _apply_to(self, vec, **kwargs):
        return self._apply(vec,**kwargs)

    @abstractmethod
    def _apply(self, vec, **kwargs):
        pass



    