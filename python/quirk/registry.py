_PRECONDITIONERS = {}

def register_preconditioner(name):
    def decorator(cls):
        if name in _PRECONDITIONERS:
            raise ValueError(f"A preconditioner with name {name!r} is already registered.")
        _PRECONDITIONERS[name] = cls
        return cls 
    return decorator

def build_preconditioner(name, A, **params):
    if name not in _PRECONDITIONERS:
        raise ValueError(f"Unknown preconditioner {name!r}.")

    return _PRECONDITIONERS[name](A,**params).op

def registered_preconditioners():
    return sorted(_PRECONDITIONERS)

# import quirk 

# _PRECONDITIONER_REGISTRY = {}

# # Add a preconditioner to the registry
# def _register_preconditioner(name, recipe):
#     existing = _PRECONDITIONER_REGISTRY.get(name)

#     # Check to make sure it doesn't already exist
#     if (existing is not None) and ((existing.__module__, existing.__qualname__) != (recipe.__module__, recipe.__qualname__)):
#         raise ValueError(
#             f"A preconditioner named {name!r} is already registered ({existing.__module__}.{existing.__qualname__})."
#         )

#     # Record 
#     _PRECONDITIONER_REGISTRY[name] = recipe
#     return recipe 

# # Users can register specific preconditioners with a class decorator.
# def register_preconditioner(name):
#     return lambda cls: _register_preconditioner(name, cls)

# # Find a preconditioner
# def _lookup_preconditioner(name):
#     try:
#         return _PRECONDITIONER_REGISTRY[name]
#     except KeyError:
#         raise ValueError(f"Unknown preconditioner {name!r}.") from None 

# # Build a preconditioner of type name
# def build_preconditioner(name, A, **params):
#     py_prec = _lookup_preconditioner(name)(A,**params)

#     if type(A)==quirk.pyplaya._LinearOperator:
#         c_prec = quirk.pyplaya.wrap_preconditioner(qlop=py_prec._op, domain=py_prec._op.domain(), range=py_prec._op.range())
#         return c_prec
#     else:
#         return py_prec

# def registered_preconditioners():
#     return sorted(_PRECONDITIONER_REGISTRY)








# _PRECONDITIONER_FACTORY_REGISTRY = {}

# # Add a preconditioner factory to the registry
# def _register_preconditioner_factory(name, recipe):
#     existing = _PRECONDITIONER_FACTORY_REGISTRY.get(name)

#     # Check to make sure it doesn't already exist
#     if (existing is not None) and ((existing.__module__, existing.__qualname__) != (recipe.__module__, recipe.__qualname__)):
#         raise ValueError(
#             f"A preconditioner factory named {name!r} is already registered ({existing.__module__}.{existing.__qualname__})."
#         )

#     # Record 
#     _PRECONDITIONER_FACTORY_REGISTRY[name] = recipe
#     return recipe 

# # Users can register preconditioner factories with a class decorator.
# def register_preconditioner_factory(name):
#     return lambda fn: _register_preconditioner_factory(name, fn)

# # Find a preconditioner factory
# def _lookup_preconditioner_factory(name):
#     try:
#         return _PRECONDITIONER_FACTORY_REGISTRY[name]
#     except KeyError:
#         raise ValueError(f"Unknown preconditioner factory {name}.") from None 

# # Build a preconditioner of type name
# def build_preconditioner_factory(name, **params):
#     return _lookup_preconditioner_factory(name)(**params)

# def registered_preconditioner_factories():
#     return sorted(_PRECONDITIONER_FACTORY_REGISTRY)
