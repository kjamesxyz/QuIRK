import quirk 

def test_linalg_smoke():
    '''
    Smoke test for LinearSolvers
    '''

    assert hasattr(quirk, "LinearOperator")
    assert hasattr(quirk, "PlayaLinearOperator")
    # assert hasattr(quirk, "LinearSolver")
    # assert hasattr(quirk, "IterativeSolver")
