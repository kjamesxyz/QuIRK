# from .linalg import *
# from .preconditioner import *
# from .utils import *

# from .linops.linop_zero import *

# from .preconds.prec_identity import *
# from .preconds.prec_jacobi import *

from . import _quirk 

from quirk import __version__

from .linalg import LinearOperator 

from .preconditioner import Preconditioner
from .preconditioner_registry import register_preconditioner

from . import preconditioner_registery, preconditioners 

from .preconds import identity, Jacobi

__all__ = [
    "__version__",
    "LinearOperator",
    "Preconditioner",
    "register_preconditioner"
]
