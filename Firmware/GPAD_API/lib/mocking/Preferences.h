/*
  Fake ESP32 Preferences (saved settings) for the native (laptop) test build
  only. Values are kept in memory. Tests clear them with
  mock_preferences::clearAll().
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
    bool isKey(const char *key);
    bool remove(const char *key);

private:
    std::string space;
};

namespace mock_preferences
{
    void clearAll();
}

#endif
