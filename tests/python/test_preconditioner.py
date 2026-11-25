import quirk

import numpy as np
import scipy.sparse as sp
import scipy.sparse.linalg as spla

class TestApply:
    def test_prec_identity_apply(self):
        rng = np.random.default_rng(42)

        I = sp.eye_array(64, format="csr")
        A = sp.random(64,64,density=0.2,format="csr",rng=rng)
    
        