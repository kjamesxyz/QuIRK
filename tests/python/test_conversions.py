import numpy as np 
import pytest 
import scipy.sparse as sp

from quirk import pyplaya as qp

rng = np.random.default_rng(42)

def make_dense(m,n):
    values = rng.standard_normal((m,n))
    return values*(rng.random((m,n)) < 0.3)

@pytest.mark.parametrize("n", [1,7,1000])
def test_vector_round_trip(n):
    ''' 
    Vectors that go to C++ and back stay the same
    '''
    x = rng.standard_normal(n)

    playa_x = qp.from_numpy(x)
    assert isinstance(playa_x, qp._Vector)

    round_trip_x = qp.to_numpy(playa_x)
    assert isinstance(round_trip_x, np.ndarray)

    np.testing.assert_array_equal(round_trip_x, x)


@pytest.mark.parametrize("x",[
    np.arange(10.0)[::-1],
    np.arange(5, dtype=np.int64),
    np.arange(5, dtype=np.float32),
    np.arange(10.0)[::2],
])
def test_vectors_with_weird_inputs(x):
    '''
    Vectors with weird memory allocations and data types also survive the round trip.
    '''
    np.testing.assert_array_equal(qp.to_numpy(qp.from_numpy(x)), x)

def test_vector_data_ownership():
    x = np.ones(4)
    y = np.copy(x)
    
    x[0] = 99.0
    assert x[0] == 99.0
    assert y[0] == 1.0

    y[1] = 5.0
    assert y[1] == 5.0


@pytest.mark.parametrize("shape", [(1,1), (5,5), (3,8), (8,3)])
def test_numpy_operator_round_trip(shape):
    '''
    Numpy 2-D arrays that got to C++ and back stay the same. 
    '''
    A = np.random.rand(*shape)
    playa_A = qp.from_numpy(A)
    assert isinstance(playa_A, qp._LinearOperator)

    round_trip_A = qp.to_numpy(playa_A)
    assert isinstance(round_trip_A, np.ndarray)

    np.testing.assert_array_equal(round_trip_A, A)


