/*
  Do-nothing LCD stand-in for the native (laptop) test build only. It exists
  so firmware headers that mention the LCD (GPAD_HAL.h) compile on a laptop.
  No test drives the LCD through it.
*/
#ifndef KRAKE_TEST_FAKE_LIQUIDCRYSTAL_I2C_H
#define KRAKE_TEST_FAKE_LIQUIDCRYSTAL_I2C_H

#include <string>

#include "Arduino.h"

class LiquidCrystal_I2C : public Print
{
public:
    LiquidCrystal_I2C(uint8_t, uint8_t, uint8_t) {}
    void init() {}
    void clear() {}
    void setCursor(uint8_t, uint8_t) {}
    void backlight() {}
    void noBacklight() {}
    void blink() {}
    void noBlink() {}
    void cursor() {}
    void noCursor() {}
};

#endif
