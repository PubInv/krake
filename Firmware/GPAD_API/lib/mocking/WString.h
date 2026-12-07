/*
  Minimal Arduino String stand-in for the native (laptop) test build only.
  Wraps std::string and offers only the parts the tested firmware files use.
*/
#ifndef KRAKE_TEST_SHIM_WSTRING_H
#define KRAKE_TEST_SHIM_WSTRING_H

#include <stddef.h>
#include <string>

class String
{
public:
    String() {}
    String(const char *text) : value((text != nullptr) ? text : "") {}
    String(const std::string &text) : value(text) {}
    explicit String(char c) : value(1, c) {}

    const char *c_str() const { return value.c_str(); }
    unsigned int length() const { return (unsigned int)value.length(); }
    char charAt(unsigned int index) const { return (index < value.length()) ? value[index] : '\0'; }
    void reserve(unsigned int size) { value.reserve(size); }

    int indexOf(char c, unsigned int from = 0) const { return toIndex(value.find(c, from)); }
    int indexOf(const char *text, unsigned int from = 0) const { return toIndex(value.find(text, from)); }
    int indexOf(const String &text, unsigned int from = 0) const { return toIndex(value.find(text.value, from)); }

    void trim()
    {
        const char *spaces = " \t\r\n\f\v";
        const size_t start = value.find_first_not_of(spaces);
        if (start == std::string::npos)
        {
            value.clear();
            return;
        }
        const size_t end = value.find_last_not_of(spaces);
        value = value.substr(start, end - start + 1);
    }

    String &operator+=(const String &other) { value += other.value; return *this; }
    String &operator+=(const char *text) { value += (text != nullptr) ? text : ""; return *this; }
    String &operator+=(char c) { value += c; return *this; }

    bool operator==(const String &other) const { return value == other.value; }
    bool operator==(const char *text) const { return value == ((text != nullptr) ? text : ""); }
    bool operator!=(const String &other) const { return !(*this == other); }
    bool operator!=(const char *text) const { return !(*this == text); }

    friend String operator+(const String &left, const String &right) { return String(left.value + right.value); }
    friend String operator+(const String &left, const char *right) { return String(left.value + ((right != nullptr) ? right : "")); }

private:
    std::string value;

    static int toIndex(size_t position) { return (position == std::string::npos) ? -1 : (int)position; }
};

#endif
