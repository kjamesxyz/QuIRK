_USER_PRECOND_FACTORY_REGISTRY = {}

def _save_precond_factory(name, cls):
    '''Adds a preconditioner class to the preconditioner factory registry'''
    _USER_PRECOND_FACTORY_REGISTRY[name] = cls
