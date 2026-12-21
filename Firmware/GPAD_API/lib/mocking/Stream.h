/*
  Minimal Arduino Stream stand-in for the native (laptop) test build only.

  All printing comes from Print (see Print.h), which records the output into a
  std::string so tests can check what the firmware wrote to the serial port.
  Reading returns nothing unless a test uses MockInputStream.
*/
#ifndef KRAKE_TEST_SHIM_STREAM_H
#define KRAKE_TEST_SHIM_STREAM_H

#include "Print.h"

class Stream : public Print
{
public:
    // Input side. The default stream has nothing to read; tests that feed
    // serial input use MockInputStream (MockInputStream.h).
    virtual int available() { return 0; }
    virtual int read() { return -1; }
};

#endif
