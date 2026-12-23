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

class TestAPI:
    def test_read_in(self, make_space):
        space = make_space(3)
        piden = qp.get_Playa_identity(space)
        # qlop = quirk.pyplaya.read_in(piden)


