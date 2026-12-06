/*
  Fake clock behind the laptop millis() stand-in (see Arduino.h in this folder).
  Tests set the time directly, so time-based firmware logic can be tested
  without waiting.
*/
#ifndef KRAKE_MOCK_CLOCK_H
#define KRAKE_MOCK_CLOCK_H

namespace mock_clock
{
    void setMillis(unsigned long now);
    void advanceMillis(unsigned long delta);
}

#endif
