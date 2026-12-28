'''
    Registry that manages all known quirk preconditioners. 
    
    Use the class decorator @register_preconditioner above your custom preconditioner
        to register it to quirk's registry.
'''
_PRECONDITIONERS = {}

# Registers a new preconditioner, provided it isn't already registered.
def register_preconditioner(name):
    def decorator(cls):
        if name in _PRECONDITIONERS:
            raise ValueError(f"A preconditioner with name {name!r} is already registered.")
        _PRECONDITIONERS[name] = cls
        return cls 
    return decorator

# Internal method used in QuirkyPreconditioner.cpp to trampoline into Python.
def build_preconditioner(name, A, **params):
    if name not in _PRECONDITIONERS:
        raise ValueError(f"Unknown preconditioner {name!r}.")

    return _PRECONDITIONERS[name](A,**params).op

# Helper that returns all registered preconditioners. 
def registered_preconditioners():
    return sorted(_PRECONDITIONERS)
