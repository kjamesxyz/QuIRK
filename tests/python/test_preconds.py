import gc
import pytest
import threading
import weakref

import scipy.sparse as sp
import numpy as np

import quirk


@pytest.fixture 
def make_space():
    #pytest helper fixture to make a vector space of n entries
    is_testing = getattr(quirk._quirk,"_testing",None)
    if is_testing is None or not hasattr(is_testing, "make_space"):
        pytest.skip("WARNING: Needs the pytest fixture quirk._quirk._testing.make_space(n)")

    return is_testing.make_space

def _abs_err(u,v):
    rtn = u.copy()
    rtn.update(-1.0, v, 1.0)
    return rtn.norm2()

def _get_vectors(A):
    x = A.domain.create_member()
    x.randomize()
    y = A.range.create_member()
    y.fill_with_constant(42.0)
    return x,y


class TestPrefabPrecs:
    def test_identity_precond(self,make_space):
        space = make_space(3)
        PlayaI = quirk._quirk.build_Playa_identity(space)
        QuirkIdenPrec = quirk.IdentityPreconditioner(PlayaI)

        
        
        

        x,_ = _get_vectors(QuirkIdenPrec)
        y = QuirkIdenPrec.apply(x)
        assert _abs_err(x,y) == 0.0

        Scipyx = sp.csr_matrix(np.array([[3],[2],[1]]))
        Quirkx = quirk.matrix_from_scipy(Scipyx)
        z = QuirkIdenPrec.apply(Quirkx)
        assert _abs_err(x,z) == 0.0
