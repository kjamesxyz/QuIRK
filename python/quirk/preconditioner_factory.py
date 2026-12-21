from .registry import register_preconditioner_factory
from .preconditioner import *

# @register_preconditioner_factory("Identity")
# def build_IdentityPreconditioner(op, **kwargs):
#     return IdentityPreconditioner(op=op, **kwargs)
