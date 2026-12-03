import gc
import pytest
import quirk 

EXPECTED_CLASSES = [
    "LinearOperator",
    "IdentityPreconditioner",
    "JacobiPreconditioner",
    "Preconditioner",
    "PreconditionerFactory"
]

EXPECTED_FUNCTIONS = [
    "as_linear_operator"
]

class TestVisibility:
    @pytest.mark.parametrize("name", EXPECTED_CLASSES)
    def test_class_is_visible(self,name):
        #Can we see all of the classes we want to see
        assert hasattr(quirk,name), f"{name} is not registered."

    @pytest.mark.parametrize("name", EXPECTED_FUNCTIONS)
    def test_function_is_visible(self,name):
        #Can we see all of the functions we want to see
        assert hasattr(quirk, name), f"{name} is not registered."
