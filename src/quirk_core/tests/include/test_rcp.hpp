#pragma once 
#include "Teuchos_RCP.hpp"

class RCPLifecycleFixture {
    public: 
        static int live_count;

        RCPLifecycleFixture() {++live_count;} //ups live_count on construction
        ~RCPLifecycleFixture() {--live_count;} //downs live_count on destruction

        int value = 0;
};

inline int RCPLifecycleFixture::live_count = 0; //set to 0


// Free constructor function designed for Python handoff
inline Teuchos::RCP<RCPLifecycleFixture> make_fixture() {
    return Teuchos::rcp(new RCPLifecycleFixture());
}
