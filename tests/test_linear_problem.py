import pytest
import quirk 

def test_linear_problem_instatiates():
    """Smoke testing LinearProblem"""
    linprob = quirk.LinearProblem()
    assert isinstance(linprob, quirk.LinearProblem())
