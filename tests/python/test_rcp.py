import gc 
import quirk 

def test_live_count():
    "Does Python build and track through RCP correctly?"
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

    assert quirk.get_live_count() == before 
