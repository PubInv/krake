/*
  Laptop stand-ins for firmware functions that live in hardware-heavy files
  (GPAD_HAL.cpp, GPAD_API.ino, spi_broker_mirror.cpp), which the native test
  build does not compile. Each stand-in records how it was called, so tests
  of smaller files (gpad_serial.cpp, mqtt_handler.cpp) can check what those
  files asked for.
*/
#ifndef KRAKE_TEST_FIRMWARE_STUBS_H
#define KRAKE_TEST_FIRMWARE_STUBS_H

#include <string>
#include <vector>

namespace firmware_stubs
{
    struct SpiMirrorCall
    {
        std::string topic;
        std::string payload;
        bool retain;
    };

    // Lines passed to interpretBuffer(), in order.
    extern std::vector<std::string> interpretedLines;
    // Number of applyInterpretedCommand() calls.
    extern int appliedCommands;
    // Number of cancelPendingAlarmAudio() calls.
    extern int audioCancels;
    // When true, the stand-in interpretBuffer() reports a JSON response.
    extern bool nextResponseIsJson;
    // Messages passed to queueSpiBrokerMirror(), in order.
    extern std::vector<SpiMirrorCall> spiMirrorCalls;

    void reset();
}

#endif
