# Does Python like my C++? 
from quirk import PlayaLinearOperator
import quirk._quirk as qq

def test_quirk_core_smoke():
    '''
    Making sure python can touch Playa stuff
    '''
    # assert hasattr(qq, "_PlayaLinearOperator")
    # assert hasattr(qq, "identity")
    # assert hasattr(qq, "add_plops")

    dummyOp = qq._PlayaLinearOperator()
    assert hasattr(dummyOp, "apply")
    assert hasattr(dummyOp, "domain")
    assert hasattr(dummyOp, "range")
    assert hasattr(dummyOp, "apply_transpose")

    dummyQop = PlayaLinearOperator(dummyOp)
    assert hasattr(dummyQop, "name")
    assert hasattr(dummyQop, "dtype")
    assert hasattr(dummyQop, "shape")
    assert hasattr(dummyQop, "apply_to")
    assert dummyQop._plop == dummyOp

def test_build_Playa_obs_in_python():
    '''
    I can touch it, but can I use it?
    '''
    
