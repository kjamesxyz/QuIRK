import quirk
import pytest

def test_precond_symbols():
    """Smoke test for Preconditioners"""
    assert hasattr(quirk, "Preconditioner")
    assert hasattr(quirk, "PreconditionerFactory")
    assert hasattr(quirk, "build_factory")

def test_reach_stub():
    """Do I make it to buildPrecondFactoryFromParams?"""
    xml = "dummy xml"
    with pytest.raises(RuntimeError):
        quirk.build_factory(xml)
