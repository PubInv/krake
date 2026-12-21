/*
  Serial port stand-in that can be fed input, for the native (laptop) test
  build only. Tests push text with feed(); the firmware reads it back one
  byte at a time with available() and read(). Output is recorded by Print.
*/
#ifndef KRAKE_TEST_MOCK_INPUT_STREAM_H
#define KRAKE_TEST_MOCK_INPUT_STREAM_H

#include <string>

#include "Stream.h"

class MockInputStream : public Stream
{
public:
    void feed(const std::string &text) { input += text; }
    size_t unread() const { return input.size() - position; }

    int available() override { return static_cast<int>(unread()); }
    int read() override
    {
        if (position >= input.size())
        {
            return -1;
        }
        return static_cast<unsigned char>(input[position++]);
    }

    void reset()
    {
        input.clear();
        position = 0;
        clear();
    }

private:
    std::string input;
    size_t position = 0;
};

#endif
