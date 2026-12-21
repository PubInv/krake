#include <map>
#include <string>

#include "LittleFS.h"
#include "Preferences.h"

LittleFSFS LittleFS;

namespace
{
    // namespace name -> (key -> value)
    std::map<std::string, std::map<std::string, std::string>> &store()
    {
        static std::map<std::string, std::map<std::string, std::string>> values;
        return values;
    }

    bool beginFails = false;

    // Number values are stored as text, like strings.
    long getNumber(const std::string &space, const char *key, long defaultValue)
    {
        auto &values = store()[space];
        auto found = values.find(key);
        return (found == values.end()) ? defaultValue : std::stol(found->second);
    }
}

bool Preferences::begin(const char *name, bool readOnly)
{
    (void)readOnly;
    if (beginFails)
    {
        return false;
    }
    space = (name != nullptr) ? name : "";
    return true;
}

size_t Preferences::putString(const char *key, const String &value)
{
    store()[space][key] = value.c_str();
    return value.length();
}

String Preferences::getString(const char *key, const String &defaultValue)
{
    auto &values = store()[space];
    auto found = values.find(key);
    return (found == values.end()) ? defaultValue : String(found->second);
}

size_t Preferences::putUChar(const char *key, uint8_t value)
{
    store()[space][key] = std::to_string(value);
    return sizeof(uint8_t);
}

uint8_t Preferences::getUChar(const char *key, uint8_t defaultValue)
{
    return static_cast<uint8_t>(getNumber(space, key, defaultValue));
}

size_t Preferences::putUShort(const char *key, uint16_t value)
{
    store()[space][key] = std::to_string(value);
    return sizeof(uint16_t);
}

uint16_t Preferences::getUShort(const char *key, uint16_t defaultValue)
{
    return static_cast<uint16_t>(getNumber(space, key, defaultValue));
}

bool Preferences::isKey(const char *key)
{
    return store()[space].count(key) > 0;
}

bool Preferences::remove(const char *key)
{
    return store()[space].erase(key) > 0;
}

namespace mock_preferences
{
    void clearAll()
    {
        store().clear();
        beginFails = false;
    }

    void setBeginFails(bool fails)
    {
        beginFails = fails;
    }
}
