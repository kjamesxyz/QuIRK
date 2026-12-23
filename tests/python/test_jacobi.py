import numpy as np
import quirk
from quirk import pyplaya as qp

def test_jacobi():
    A = qp.from_numpy(np.array([[2.0,1.0], [1.0,4.0]]))
    P = quirk.build_preconditioner("Jacobi", A)
    x = A.domain().create_member()
    x.set_to_constant(1.0)
    np.testing.assert_allclose(qp.to_numpy(P.apply(x)), [0.5,0.25])
