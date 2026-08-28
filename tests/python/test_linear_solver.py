import quirk 

def test_liner_solver_instantiates():
    """Smoke test linear solvers"""
    solver = quirk.LinearSolver()
    assert solver is not None
