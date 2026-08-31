class NamedObject:
  '''
  NamedObject is a base class for objects with names (wow).
  '''
  def __new__(cls,**kwargs):
    return super(NamedObject,cls).__new__(cls)

  def __init__(self, name='', **kwargs):
    self.name = name

  def _rename(self, new_name):
    '''
    Allows for name changes.
    Not recommended for end user.
    '''
    self.name = new_name

class State(NamedObject):
  '''
  State is a base class for solvers and iterative methods.
  The idea is to make this as flexible as possible. 
  It essentially just holds numbers in a way that can be updated in-place. 
  '''
  def __new__(cls,**kwargs):
    return super(State,cls).__new__(cls)
  
  def __init__(self,name="Unknown State",**kwargs):
    super().__init__(name,**kwargs)
    for key, value in kwargs.items():
      setattr(self, key, value)

  def __str__(self):
    return f'StateObject {self.name} has the following attributes:'

  def track(self,**kwargs):
    '''
    Allows user to pass in a new attribute to the state. 
    If the passed in attribute already exists, it is overwritten. 
    '''
    for key, value in kwargs.items():
      setattr(self, key, value)

