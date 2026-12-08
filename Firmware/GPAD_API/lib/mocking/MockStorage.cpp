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
}

bool Preferences::begin(const char *name, bool readOnly)
{
    (void)readOnly;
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
    }
}
