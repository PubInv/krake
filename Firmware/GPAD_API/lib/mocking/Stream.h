/*
  Minimal Arduino Stream stand-in for the native (laptop) test build only.

  Records everything printed into a std::string, so tests can check what the
  firmware wrote to the serial port.
*/
#ifndef KRAKE_TEST_SHIM_STREAM_H
#define KRAKE_TEST_SHIM_STREAM_H

#include <stdint.h>
#include <string.h>
#include <string>

// On the ESP32, F() keeps string literals in flash. On a laptop it does nothing.
#ifndef F
#define F(text) (text)
#endif

class Stream
{
public:
    std::string output;

    void print(const char *text) { output += (text != nullptr) ? text : ""; }
    void print(char c) { output += c; }
    void print(int value) { output += std::to_string(value); }
    void print(unsigned int value) { output += std::to_string(value); }
    void print(long value) { output += std::to_string(value); }
    void print(unsigned long value) { output += std::to_string(value); }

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
