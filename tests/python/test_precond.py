import numpy as np
import pytest
import quirk
import quirk.pyplaya as qp
import scipy.sparse as sp


@pytest.fixture
def make_space():
    is_testing = getattr(qp, "_testing", None)
    if is_testing is None or not hasattr(is_testing, "make_space"):
        pytest.skip("WARNING: Needs the pytest fixture quirk.pyplaya._testing.make_space(n)")

    return is_testing.make_space

class TestJacobi:
    def test_Jacobi_with_scipy(self,make_space):
        rng = np.random.default_rng(42)
        A = sp.random(3,3, format="csr", density=1.0,rng=rng)
        J = quirk.build_preconditioner("Jacobi",A)

        assert isinstance(A, sp.csr_matrix)
        assert isinstance(J, quirk.Preconditioner)
        assert isinstance(J, quirk.JacobiPreconditioner)

        x = sp.random(3,1, format="csr", density=1.0, rng=rng)
        _x = quirk.wrap_scipy_csr(x)
        # space = make_space(3)
        # x = space.create_member()
        # x.randomize()

        y = J.apply(_x)

        diag = A.diagonal()
        D = sp.diags(1/diag, format="csr")
        print("diag = ", diag)
        print("D = ", D)

        # Jop = J._op
        # print("type of Jop = ",type(Jop))
