from IRKRadauIIA import *
from IRKGaussLegendre import *
import numpy as np

#Generates butcher tables

def className(type,stages):
  return 'IRK{}{}'.format(type,stages)

IRKClassMap = {
  'IRKGaussLegendre1' : IRKGaussLegendre1,
  'IRKGaussLegendre2' : IRKGaussLegendre2,
  'IRKGaussLegendre3' : IRKGaussLegendre3,
  'IRKGaussLegendre4' : IRKGaussLegendre4,
  'IRKGaussLegendre5' : IRKGaussLegendre5,
  'IRKGaussLegendre6' : IRKGaussLegendre6,
  'IRKGaussLegendre7' : IRKGaussLegendre7,
  'IRKGaussLegendre8' : IRKGaussLegendre8,
  'IRKRadauIIA1' : IRKRadauIIA1,
  'IRKRadauIIA2' : IRKRadauIIA2,
  'IRKRadauIIA3' : IRKRadauIIA3,
  'IRKRadauIIA4' : IRKRadauIIA4,
  'IRKRadauIIA5' : IRKRadauIIA5,
  'IRKRadauIIA6' : IRKRadauIIA6,
  'IRKRadauIIA7' : IRKRadauIIA7,
  'IRKRadauIIA8' : IRKRadauIIA8
}


class ButcherData:
  def __init__(self, type, stages):
    """
    Store the Butcher table and associated information for an IRK method 
    of specified type and stage number.
    
    Arguments:
        type -- name of method, values 'GaussLegendre' or 'RadauIIA'
        stages -- number of stages, values 1 through 8
    """
    irk = IRKClassMap[className(type,stages)]
    self.name = '{}({})'.format(type,stages)
    self.A = irk.A
    self.b = irk.b
    self.c = irk.c
    self.AInv = irk.AInv
    self.lam = irk.lam
    self.r = irk.r

  def description(self):
    return self.name
  
  def dump(self):
    
    with np.printoptions(precision=16):
      print('IRK method ', self.name)
      print('nodes c = \n', self.c)
      print('weights b = \n', self.b)
      print('matrix A = \n', self.A)
      print('matrix A^{-1} = \n', self.AInv)
      print('eigenvalues [Re(lam), Im(lam)] are \n', self.lam)
      print('adj poly coeffs = \n', self.r)


if __name__=='__main__':

  for m in ('GaussLegendre', 'RadauIIA'):
    for s in range(1,9):
      butch = ButcherData(m,s)
      butch.dump()
      print('\n\n\n')



