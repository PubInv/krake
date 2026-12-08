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

unsigned long millis();
void delay(unsigned long ms);

// No real pins on a laptop: every pin reads low.
inline int digitalRead(uint8_t) { return 0; }

// Stand-in for the ESP32 USB serial port. Output is recorded, not sent.
extern Stream Serial;

#endif
