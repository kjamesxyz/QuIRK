import gc
import pytest
import threading
import weakref

import quirk
import quirk._quirk as qq
import quirk.preconditioner_registry as registry
from quirk.preconditioner_registry import register_preconditioner, build_preconditioner
from quirk.preconditioner import Preconditioner

@pytest.fixture 
def make_space():
    #pytest helper fixture to make a vector space of n entries
    is_testing = getattr(qq,"_testing",None)
    if is_testing is None or not hasattr(is_testing, "make_space"):
        pytest.skip("WARNING: Needs the pytest fixture quirk._quirk._testing.make_space(n)")

    return is_testing.make_space

def _abs_err(u,v):
    rtn = u.copy()
    rtn.update(-1.0, v, 1.0)
    return rtn.norm2()

def _get_vectors(A):
    x = A.domain().create_member()
    x.randomize()
    y = A.range().create_member()
    y.fill_with_constant(42.0)
    return x,y

class DummyPrecond(Preconditioner):
    def __init__(self, A):
        super().__init__(A)

    def _apply(self, x):
        return 0

@register_preconditioner("counter")
class CounterPreconditioner(Preconditioner):
    def __init__(self,op,**kwargs):
        super().__init__(name="counter", op=op)
        self.calls = 0

    def _apply(self, x):
        self.calls += 1
        return x

class TestRegistry:
    def test_identity_is_registered(self):
        assert "Identity" in registry.registered_preconditioners()

    def test_counter_is_registered(self):
        assert "counter" in registry.registered_preconditioners()

    def test_jacobi_is_registered(self):
        assert "Jacobi" in registry.registered_preconditioners()

    def test_unknown_name_error(self):
        with pytest.raises(ValueError, match="Unknown preconditioner"):
            registry._lookup_preconditioner("not_a_precond")

class TestRuntime:
    def test_playa_identity_prec_works_in_python(self,make_space):
        space = make_space(8)
        PI = quirk._quirk.build_Playa_identity(space)
        x,y = _get_vectors(PI)
        PI.apply_into(x,y)
        assert _abs_err(x,y) == 0.0

    def test_only_one_cpp_call_per_apply(self,make_space):
        space = make_space(8)
        PI = quirk._quirk.build_Playa_identity(space)
        x,y = _get_vectors(PI)


        precond = CounterPreconditioner(PI)
        handle = precond._handle

        for _ in range(5):
            precond.apply(x)

        assert precond.calls == 5

    def test_handles_keep_python_object_alive(self,make_space):
        space = make_space(8)
        PI = quirk._quirk.build_Playa_identity(space)
        x,y = _get_vectors(PI)

        handle = CounterPreconditioner(PI)._handle
        handle.apply_into(x,y)
        assert _abs_err(x,y) == 0.0

    def test_test_for_memory_leaks(self,make_space):
        space = make_space(8)
        PI = quirk._quirk.build_Playa_identity(space)
        x,y = _get_vectors(PI)

        precond = CounterPreconditioner(PI)
        ref = weakref.ref(precond)
        handle = precond._handle
        del handle, precond
        gc.collect()
        assert ref() is None

    def test_stress_scope_lock(self,make_space):
        space = make_space(8)
        PI = quirk._quirk.build_Playa_identity(space)

        precond = CounterPreconditioner(PI)
        handle = precond._handle 
        failures = []

        def work():
            try:
                x,y = _get_vectors(PI)
                for _ in range(200):
                    y = precond.apply(x)
                if _abs_err(x,y) != 0.0:
                    failures.append("oops")
            except Exception as e:
                failures.append(repr(e))

        threads = [threading.Thread(target=work) for _ in range(4)]
        for t in threads:
            t.start()
            t.join(timeout=30)

        assert all(not t.is_alive() for t in threads), "A thread has gotten stuck."
        assert failures == []
        assert precond.calls == 800

    def test_Jacobi_prec(self,make_space):
        space = make_space(8)
        PIden = quirk._quirk.build_Playa_identity(space)

        J = build_preconditioner(name="Jacobi",A=PIden)
