/*
  Fake ESP32 Preferences (saved settings) for the native (laptop) test build
  only. Values are kept in memory. Tests clear them with
  mock_preferences::clearAll() and can make opening storage fail with
  mock_preferences::setBeginFails().
*/
#ifndef KRAKE_TEST_FAKE_PREFERENCES_H
#define KRAKE_TEST_FAKE_PREFERENCES_H

#include <string>

#include "Arduino.h"

class Preferences
{
public:
    bool begin(const char *name, bool readOnly = false);
    void end() {}
    size_t putString(const char *key, const String &value);
    String getString(const char *key, const String &defaultValue = String());
    size_t putUChar(const char *key, uint8_t value);
    uint8_t getUChar(const char *key, uint8_t defaultValue = 0);
    size_t putUShort(const char *key, uint16_t value);
    uint16_t getUShort(const char *key, uint16_t defaultValue = 0);
    bool isKey(const char *key);
    bool remove(const char *key);

private:
    std::string space;
};

namespace mock_preferences
{
    void clearAll();
    // When true, every Preferences::begin() fails, as if the flash storage
    // could not be opened.
    void setBeginFails(bool fails);
}

#endif
