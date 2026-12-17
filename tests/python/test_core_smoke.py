import gc 
import pytest 
import quirk 

from quirk import _quirk

EXPECTED_CLASSES = [
    "_PlayaDenseSerialMatrix",
    "_PlayaLinearOperator",
    "_PlayaVectorSpace",
    "_PlayaVector"
]

EXPECTED_METHODS = [
    ("_PlayaDenseSerialMatrix", "apply"),
    ("_PlayaLinearOperator", "domain"),
    ("_PlayaLinearOperator", "range"),
    ("_PlayaLinearOperator", "apply"),
    ("_PlayaLinearOperator", "apply_into"),
    ("_PlayaVectorSpace", "dim"),
    ("_PlayaVectorSpace", "create_member"),
    ("_PlayaVector", "randomize"),
    ("_PlayaVector", "fill_with_constant"),
    ("_PlayaVector", "copy"),
    ("_PlayaVector", "update"),
    ("_PlayaVector", "norm2")
]

EXPECTED_FUNCTIONS = [
    "build_Playa_identity"
]

def _docstring(obj):
    #Helper function to write an object's call signature
    return getattr(obj, "__doc__", None) or ""

@pytest.fixture 
def make_space():
    #pytest helper fixture to make a vector space of n entries
    is_testing = getattr(_quirk,"_testing",None)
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
            if member is (not None) and ("Playa::" in _docstring(member)):
                defects.append(f"{class_name}.{method_name}")

        for name in EXPECTED_FUNCTIONS:
            #Check functions
            func = getattr(_quirk, name, None)
            if func is (not None) and ("Playa::" in _docstring(func)):
                defects.append(name)

        assert not defects, f"Unregistered signatures detected in {defects}"

    def test_argument_names(self):
        #Are there any arguments with unbound names? 
        doc = _docstring(_quirk._PlayaLinearOperator.apply_into) 
        assert "x:" in doc and "y:" in doc, f"apply_into arguments have missing names. Docstring was {doc}"
    

class TestCalls:
    #Can we build a space quickly?
    def test_space_size(self, make_space):
        assert make_space(8).dim() == 8

    #Can a space make a vector?
    def test_space_can_make_vectors(self, make_space):
        x = make_space(8).create_member()
        assert type(x).__name__ == "_PlayaVector"

    #Can I call all vector methods?
    def test_vector_methods_run(self, make_space):
        space = make_space(8)
        x = space.create_member()
        y = space.create_member()
        x.randomize()
        y.fill_with_constant(1.0)
        z = x.copy()
        z.update(2.0, y, 1.0)
        assert z.norm2() > 0.0

    #Can I build an identity
    def test_identity_builds(self, make_space):
        op = _quirk.build_Playa_identity(make_space(8))
        assert type(op).__name__ == "_PlayaLinearOperator"

    #Can I call op methods on the built identity?
    def test_op_reports_Space(self, make_space):
        op = _quirk.build_Playa_identity(make_space(8))
        assert op.domain().dim() == 8
        assert op.range().dim() == 8

    #Can I apply?
    def test_op_apply_into(self,make_space):
        space = make_space(8)
        op = _quirk.build_Playa_identity(space)
        x = space.create_member()
        x.fill_with_constant(3.0)
        y = space.create_member()
        y.fill_with_constant(0.0)
        op.apply_into(x,y)
        assert y.norm2() == pytest.approx(x.norm2())

    #Does the operator remember who it is after life-changing trauma?
    def test_viva_la_op(self,make_space):
        space = make_space(8)
        op = _quirk.build_Playa_identity(space)
        del space 
        gc.collect()
        assert op.domain().dim() == 8

    #Does the interpreter get lost to the sauce?
    def test_no_mem_leak(self,make_space):
        space = make_space(64)
        op = _quirk.build_Playa_identity(space)
        x = space.create_member()
        x.randomize()
        y = space.create_member()
        for _ in range(2000):
            op.apply_into(x,y)
        assert y.norm2() == pytest.approx(x.norm2())
