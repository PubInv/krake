/*
  Minimal Arduino stand-in for the native (laptop) test build only.

  Lets firmware files such as alarm_api.cpp and WiFiManagerOTA.cpp compile on a
  laptop without changing them. It lives in lib/mocking, which the ESP32 build
  ignores (lib_ignore in platformio.ini), so the real Arduino.h is used there.

  millis() reads a fake clock that tests set with MockClock.h. delay() moves
  that fake clock forward instead of waiting.
*/
#ifndef KRAKE_TEST_SHIM_ARDUINO_H
#define KRAKE_TEST_SHIM_ARDUINO_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "WString.h"
#include "Print.h"
#include "Stream.h"

typedef uint8_t byte;

unsigned long millis();
void delay(unsigned long ms);

// On the ESP32, yield() lets background tasks run. On a laptop it does nothing.
inline void yield() {}

// Arduino's constrain(): keep a value between a lower and upper limit.
#ifndef constrain
#define constrain(value, low, high) ((value) < (low) ? (low) : ((value) > (high) ? (high) : (value)))
#endif

// No real pins on a laptop: every pin reads low.
inline int digitalRead(uint8_t) { return 0; }

// Stand-in for the ESP32 USB serial port. Output is recorded, not sent.
extern Stream Serial;

// Stand-in for the ESP32 hardware UARTs (COM port). Behaves like any Stream.
class HardwareSerial : public Stream
{
};

#endif
