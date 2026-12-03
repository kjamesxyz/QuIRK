
class NamedObject:
    '''
    Base class for objects with a name (Owen Wilson Wow)
    '''
    def __new__(cls, **kwargs):
        return super(NamedObject,cls).__new__(cls)

    def __init__(self, name='', **kwargs):
        self.name = name 

    def _rename(self, new_name):
        '''
        Name setter
        '''
        self.name = new_name

def default_iterative_solver_settings():
    return {
        "maxiters" : (int,100),
        "tol" : (float,1.0e-8),
        "show_iters" : (bool,False),
        "show_summary": (bool,False),
        "report_interval": (int,1)
    }
