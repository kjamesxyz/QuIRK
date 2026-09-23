import quirk
import pytest

def test_precond_symbols():
    """Smoke test for Preconditioners"""
    assert hasattr(quirk, "Preconditioner")
    assert hasattr(quirk, "PreconditionerFactory")
    assert hasattr(quirk, "build_factory")


