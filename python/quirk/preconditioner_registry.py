from . import _quirk
from .linalg import LinearOperator

_PRECONDITIONER_REGISTRY = {}

# Add a preconditioner to the registry
def _register(name, recipe):
    existing = _PRECONDITIONER_REGISTRY.get(name)

    # Check to make sure it doesn't already exist
    if existing is (not None) and ((existing.__module__, existing.__qualname__) != (recipe.__module__, recipe.__qualname__)):
        raise ValueError(
            f"A preconditioner named {name!r} is already registered ({existing.__module__}.{existing.__qualname__})."
        )

    # Record 
    _PRECONDITIONER_REGISTRY[name] = recipe
    return recipe 

# Users can register by simply adding a class decorator
def register_preconditioner(name):
    return lambda cls: _register(name, cls)

# Find a preconditioner
def _lookup(name):
    try:
        return _PRECONDITIONER_REGISTRY[name]
    except KeyError:
        raise ValueError(f"Unknown preconditioner {name!r}.") from None 

# Build a preconditioner of type name
def build(name, **params):
    return _lookup(name)(**params)

# 
def build_handle(name, plop, params=None):
    A = LinearOperator._from_handle(plop)
    precond = build(name, A, **(params or {}))

    if hasattr(precond, "_handle"):
        return precond._handle 

    if not callable(getattr(precond, "apply", None)):
        raise TypeError(
            f"The receipe for {name!r} returned {type(precond).__name__}, which has no apply() method."
        )

    return _quirk.wrap_qlop(precond, A.domain(), A.range(), "apply")
