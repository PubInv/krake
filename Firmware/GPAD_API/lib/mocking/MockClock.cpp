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

// On a laptop, delay() does not wait. It moves the fake clock forward, so
// firmware loops that wait for a timeout finish straight away.
void delay(unsigned long ms)
{
    fakeNowMillis += ms;
}

Stream Serial;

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
