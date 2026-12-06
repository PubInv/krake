/*
  Minimal Arduino stand-in for the native (laptop) test build only.

  Lets firmware files such as alarm_api.cpp compile on a laptop without
  changing them. It lives in lib/mocking, which the ESP32 build ignores
  (lib_ignore in platformio.ini), so the real Arduino.h is used there.

  millis() reads a fake clock that tests set with MockClock.h.
*/
#ifndef KRAKE_TEST_SHIM_ARDUINO_H
#define KRAKE_TEST_SHIM_ARDUINO_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "Stream.h"

unsigned long millis();

#endif
