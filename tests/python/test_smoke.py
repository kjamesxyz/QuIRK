import gc 
import pytest 
import quirk 

from quirk import _quirk

EXPECTED_CLASSES = [
    "_PlayaLinearOperator",
    "_PlayaVectorSpace",
    "_PlayaVector"
]

EXPECTED_METHODS = [
    ("_PlayaLinearOperator", "domain"),
    ("_PlayaLinearOperator", "range"),
    ("_PlayaLinearOperator", "apply"),
    ("_PlayaLinearOperator", "apply_transpose"),
    ("_PlayaVectorSpace", "dim"),
    ("_PlayaVectorSpace", "create_member"),
    ("_PlayaVector", "random"),
    ("_PlayaVector", "fill_with_constant"),
    ("_PlayaVector", "copy"),
    ("_PlayaVector", "update"),
    ("_PlayaVector", "norm2")
]

EXPECTED_FUNCTIONS = [
    "build_identity"
]

def _docstring(obj):
    #Helper function to write an object's call signature
    return getattr(obj, "__doc__", None) or ""

@pytest.fixture 
def make_space():
    #pytest helper fixture to make a vector space of n entries
    is_testing = getattr(_quirk,"testing",None)
    if is_testing is None or not hasattr(is_testing, "make_space"):
        pytest.skip("WARNING: Needs the pytest fixture quirk._quirk._testing.make_space(n)")

    return is_testing.make_space


class TestVisibility:
    @pytest.mark.parametrize("name", EXPECTED_CLASSES)
    def test_class_is_visible(self,name):
        #Can we see all of the classes we want to see
        assert hasattr(_quirk,name), f"{name} is not registered."

    @pytest.mark.parametrize("class_name, method_name", EXPECTED_METHODS)
    def test_method_is_visible(self, class_name, method_name):
        #Can we see all of the classe methods we want to see
        cls = getattr(_quirk, class_name)
        assert callable(getattr(cls, method_name, None)), f"{class_name}.{method_name} is missing."

    @pytest.mark.parametrize("name", EXPECTED_FUNCTIONS)
    def test_function_is_visible(self,name):
        #Can we see all of the functions we want to see
        assert hasattr(_quirk, name), f"{name} is not registered."


    def test_signatures(self):
        #Are there any unbound call signatures in class methods and functions?
        defects = [] 
        for class_name, method_name in EXPECTED_METHODS:
            #Check class methods
            member = getattr(getattr(_quirk, class_name, None), method_name, None)
            if member is not None and "Playa::" in _docstring(member):
                defects.append(f"{class_name}.{method_name}")

        for name in EXPECTED_FUNCTIONS:
            #Check functions
            func = getattr(_quirk, name, None)
            if func is not None and "Playa::" in _docstring(func):
                defects.append(name)

        assert not defects, f"Unregistered signatures detected in {defects}"

    def test_argument_names(self):
        #Are there any arguments with unbound names? 
        doc = _docstring(_quirk._PlayaLinearOperator.apply) 
        assert "x:" in doc and "y:" in doc, f"apply arguments have missing names. Docstring was {doc}"

