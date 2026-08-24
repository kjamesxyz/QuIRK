import gc 
import quirk 

def test_live_count():
    #Does Python build and track through RCP correctly?
    #start from live_count = 0
    before = quirk.get_live_count()

    #build an object with RCP
    object = quirk.RCPLifecycleFixture()

    #this should add one to live_count 
    assert quirk.get_live_count() == before + 1

    #delete the RCP object
    del object 

    #make absolutely sure Python cleaned up its mess
    gc.collect()

    #this should have subtacted one from live_count
    assert quirk.get_live_count() == before 

def test_ownership():
    #Can Python grab RCP information from C++ correctly"
    #start from live_count = 0
    before = quirk.get_live_count()

    #make a c++ fixture
    object = quirk.make_fixture()

    #this should increase live_count by 1
    assert quirk.get_live_count() == before + 1 

    #C++ built it to have value=0. Does python see this?
    assert object.value == 0

    #delete the RCP object 
    del object 

    #make absolutely sure Python cleaned up its mess
    gc.collect()

    #this should have subtacted one from live_count
    assert quirk.get_live_count() == before 

def test_leakage():
    #Does it handle more than 1 object correctly?
    #start from live_count = 0
    before = quirk.get_live_count()

    #build, change, and deconstruct 1000 objects in rapid succession
    for _ in range(1000):
        object = quirk.RCPLifecycleFixture()
        object.value = 1

    #since object is overwritten each time, we should only have one living object
    assert quirk.get_live_count() == before + 1 

    #since we changed its value, it should be 1 now
    assert object.value == 1

    #delete the RCP object 
    del object 

    #make absolutely sure Python cleaned up its mess
    gc.collect()

    #this should have subtacted one from live_count
    assert quirk.get_live_count() == before 
