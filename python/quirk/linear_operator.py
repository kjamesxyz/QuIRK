import quirk 

class LinearOperator:
    __slots__ = ("_h",)
    def __init__(self, handle=None):
        self._h = handle


# from abc import abstractmethod

# import scipy.sparse as sp
# import numpy as np 



# class LinearOperator:
#     '''
#     This will be subclassed by users 
#     '''
#     def __init__(self, name="Untitled Quirky Linear Operator", op=None, **kwargs):
#         self._name = name
#         self._op = op

#     def domain(self):
#         return self._op.domain()

#     def range(self):
#         return self._op.range()

#     def apply(self, A):
#         return self._apply(A)

#     @abstractmethod
#     def _apply(self, A):
#         pass 

# def wrap_scipy_csr(A):
#     '''
#     User-level function to wrap a scipy matirx to a _PlayaLinearOperator
#     '''
#     return quirk.pyplaya.wrapScipyCSR(A.shape[0], A.shape[1], A.indptr, A.indices, A.data)

        