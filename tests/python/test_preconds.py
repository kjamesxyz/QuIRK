import quirk
import pytest

import numpy as np 
import xml.etree.ElementTree as ET 

def test_precond_symbols():
    """Smoke test for Preconditioners"""
    assert hasattr(quirk, "Preconditioner")
    assert hasattr(quirk, "PreconditionerFactory")
    assert hasattr(quirk, "build_factory")

def test_ctors_and_attrs():
    '''Smoke test for constructors in _precond.py'''
    GSLFac = quirk.GaussSeidelPreconditionerFactory()
    assert(isinstance(GSLFac, quirk.GaussSeidelPreconditionerFactory))

    A = np.identity(2)
    GSLPrec = GSLFac._build_preconditioner(A)
    assert(isinstance(GSLPrec, quirk.GaussSeidelPreconditioner))

    assert(np.array_equal(A,GSLPrec._A))
    assert(GSLPrec.shape[0] == 2)
    assert(GSLPrec._n == 2)

def test_matvec():
    '''Checks to see if matvecs are being computed correctly '''
    GSLFac = quirk.GaussSeidelPreconditionerFactory()

    A = np.identity(2)
    GSLPrec = GSLFac._build_preconditioner(A)

    x = np.array([2,3])

    b = A @ x
    quirkyb = GSLPrec.matvec(x)
    assert(np.array_equal(b,quirkyb))

def test_param_list():
    '''Does get_parameter_list create the correct file?'''
    GSLFac = quirk.GaussSeidelPreconditionerFactory()
    
    A = np.identity(2)
    GSLPrec = GSLFac._build_preconditioner(A)

    plist = GSLPrec.get_parameter_list()
    GSLPrec.export_parameter_list(path="tests/python/test-GSL-prec.xml")
