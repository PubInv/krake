/*
  Minimal Arduino Stream stand-in for the native (laptop) test build only.

  All printing comes from Print (see Print.h), which records the output into a
  std::string so tests can check what the firmware wrote to the serial port.
*/
#ifndef KRAKE_TEST_SHIM_STREAM_H
#define KRAKE_TEST_SHIM_STREAM_H

#include "Print.h"

class Stream : public Print
{
};

#endif
