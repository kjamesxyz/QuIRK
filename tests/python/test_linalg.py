import quirk
import quirk._quirk as qq

import pytest
import numpy as np
import scipy.sparse as sp
import scipy.sparse.linalg as spla


@pytest.fixture 
def make_space():
    #pytest helper fixture to make a vector space of n entries
    is_testing = getattr(qq,"_testing",None)
    if is_testing is None or not hasattr(is_testing, "make_space"):
        pytest.skip("WARNING: Needs the pytest fixture quirk._quirk._testing.make_space(n)")

    return is_testing.make_space


class TestPloperations:
    def test_plops_add(self, make_space):
        rng = np.random.default_rng(42) 
        x = rng.standard_normal(8)

        space = make_space(8)
        PI = qq.build_identity(space)
        QI = qq.LinearOperator(PI)
        
        A = QI + QI
        assert isinstance(A, qq.LinearOperator)

        y = A.apply(x)
        assert np.linalg.norm(y) == 2*np.linalg.norm(x)

class TestPythonLinopsApply:
    def test_linop_zero_apply(self):
        rng = np.random.default_rng(42)

        x = sp.random(8,1,density=0.2,format="csr",rng=rng)
        zero_op = quirk.ZeroOperator()
        z = zero_op.apply_to(vec=x)

        assert spla.norm(z) == 0

class TestPlopsApply:
    def test_playa_identity_apply(self, make_space):
        rng = np.random.default_rng(42)

        space = make_space(8)
        PI = qq.build_identity(space)

        x = space.create_member()
        x.random()

        y = space.create_member()
        PI.apply(x,y)
        assert( y.norm2() == x.norm2())

        
