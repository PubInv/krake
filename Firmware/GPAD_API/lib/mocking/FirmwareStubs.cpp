#include "FirmwareStubs.h"

#include "Arduino.h"
#include "GPAD_HAL.h"

namespace firmware_stubs
{
    std::vector<std::string> interpretedLines;
    int appliedCommands = 0;
    int audioCancels = 0;
    bool nextResponseIsJson = false;
    std::vector<SpiMirrorCall> spiMirrorCalls;

    void reset()
    {
        interpretedLines.clear();
        appliedCommands = 0;
        audioCancels = 0;
        nextResponseIsJson = false;
        spiMirrorCalls.clear();
    }
}

// From GPAD_API.ino: MQTT topic for acknowledgements.
char publish_Ack_Topic[64] = "KRAKE_TEST_ACK";

// From GPAD_HAL.cpp. GPAD_HAL.h builds a version object in every file that
// includes it, so these two constructors must exist.
gpad_hal::SemanticVersion::SemanticVersion(uint8_t major, uint8_t minor, uint8_t patch)
    : major(major), minor(minor), patch(patch) {}
gpad_hal::GPAD_API::GPAD_API(SemanticVersion version) : version(version) {}

InterpretedCommand interpretBuffer(char *buf, int rlen, Stream *)
{
    firmware_stubs::interpretedLines.push_back(std::string(buf, rlen));
    InterpretedCommand result;
    result.responseIsJson = firmware_stubs::nextResponseIsJson;
    return result;
}

void cancelPendingAlarmAudio()
{
    firmware_stubs::audioCancels++;
}

// From GPAD_API.ino.
void applyInterpretedCommand(const InterpretedCommand &, Stream *)
{
    firmware_stubs::appliedCommands++;
}

// From spi_broker_mirror.cpp.
bool queueSpiBrokerMirror(const char *topic, const char *payload, bool retain)
{
    firmware_stubs::spiMirrorCalls.push_back({topic, payload, retain});
    return true;
}
