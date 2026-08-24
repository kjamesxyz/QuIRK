#This class has become deprecated. New class will be State, LinearSolverState. 

class SolutionObject:
    '''
    This is an object that contains information about the
    solution from some method. 
    '''
    def __init__(self, status=False, soln=None, resid=1e8, iters=0, exit_code=0, msg=None):
        '''
        Constructor
        '''
        self._status = status 
        self._soln = soln 
        self._resid = resid 
        self._iters = iters 
        self._exit_code = exit_code 
        self._msg = msg 

    def status(self):
        '''
        Returns a boolean that indicates if the solve was successful.
        '''
        return self._status 
    
    def soln(self):
        '''
        Returns the computed solution. 
        If solve failed, indicates this to the user and returns None-type object.
        '''
        return self._soln 

    def resid(self):
        '''
        Returns the residual in the solve. 
        If solve failed, indicates this to the user and returns a None-type object.
        '''
        return self._resid
    
    def iters(self):
        '''
        Returns the number of iterations used. If noniterative method, 0 is returned. 
        If solve failed, indicates the number of successful iterations. 
        '''
        #I need to come back to this. Doesn't actually do this ^^^ rn. 
        return self._iters

    def exit_code(self):
        '''
        Returns an exit code for the solver. Codes given below.
            0: Success (no error)
            1: Unsupported argument type (init error)
            2: Mathematical discrepency (init error)
            3: _solve error
            127: Default
        '''
        if self._status == True:
            self._exit_code = 0
        
        return self._exit_code 

    def msg(self):
        '''
        Returns the given message.
        '''
        return self._msg
    
    def __str__(self):
        '''
        Returns a string describing this object
        '''
        rtn = "SolutionObject information: \n \t Solution found: {} \
        \n \t Solution computed: {} \
        \n \t Residual computed: {} \
        \n \t Number of iterations: {}".format(self._status, self._soln, self._resid, self._iters)
        return rtn

