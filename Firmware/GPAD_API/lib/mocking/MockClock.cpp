#include "Arduino.h"
#include "MockClock.h"

namespace
{
    unsigned long fakeNowMillis = 0;
}

unsigned long millis()
{
    return fakeNowMillis;
}

namespace mock_clock
{
    void setMillis(unsigned long now)
    {
        fakeNowMillis = now;
    }

    void advanceMillis(unsigned long delta)
    {
        fakeNowMillis += delta;
    }
}
