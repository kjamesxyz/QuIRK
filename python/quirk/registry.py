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
