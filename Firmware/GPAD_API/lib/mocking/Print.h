/*
  Minimal Arduino Print stand-in for the native (laptop) test build only.

  Records everything printed into a std::string, so tests can check what the
  firmware wrote.
*/
#ifndef KRAKE_TEST_SHIM_PRINT_H
#define KRAKE_TEST_SHIM_PRINT_H

#include <stdint.h>
#include <string.h>
#include <string>

#include "WString.h"

// On the ESP32, F() keeps string literals in flash. On a laptop it does nothing.
#ifndef F
#define F(text) (text)
#endif

class Print
{
public:
    std::string output;

    virtual ~Print() {}

    // Single-byte output. Classes such as the firmware's LCDWrapper override
    // this; by default the byte is recorded like any other output.
    virtual size_t write(uint8_t b)
    {
        output += static_cast<char>(b);
        return 1;
    }

    void print(const char *text) { output += (text != nullptr) ? text : ""; }
    void print(const String &text) { output += text.c_str(); }
    void print(char c) { output += c; }
    void print(int value) { output += std::to_string(value); }
    void print(unsigned int value) { output += std::to_string(value); }
    void print(long value) { output += std::to_string(value); }
    void print(unsigned long value) { output += std::to_string(value); }
    void print(long long value) { output += std::to_string(value); }
    void print(unsigned long long value) { output += std::to_string(value); }

    void println() { output += "\r\n"; }
    template <typename T>
    void println(T value)
    {
        print(value);
        println();
    }

    void clear() { output.clear(); }
    bool contains(const char *text) const { return output.find(text) != std::string::npos; }
};

#endif
