/*
  Laptop tests for how the Krake reads commands from a serial port
  (GPAD_API/gpad_serial.cpp, processSerial).

  processSerial() collects characters into a line and, when the line ends,
  hands it to interpretBuffer() (in GPAD_HAL.cpp) to run. GPAD_HAL.cpp is
  hardware-heavy and is not built on a laptop, so lib/mocking/FirmwareStubs
  stands in for it and records each line it receives. What a command does
  (s, u, h, aN...) is outside these tests; they only check that lines are
  read correctly, one at a time, and that bad input is handled safely.

  Line rules checked here (current firmware behaviour):
    - A line ends with \n. \r is ignored anywhere, so \r\n also works.
    - Empty lines are ignored.
    - At most one command is handled per call, so the main loop stays quick.
    - A line longer than 130 characters is thrown away with an error.
*/
#include <unity.h>
#include <string>

#include "Arduino.h"
#include "FirmwareStubs.h"
#include "MockInputStream.h"
#include "alarm_api.h"
#include "gpad_serial.h"

static MockInputStream input;
static Stream debug;

static const size_t MAX_LINE = 130; // COMMAND_BUFFER_SIZE - 1 in gpad_serial.cpp

void setUp(void)
{
    firmware_stubs::reset();
    input.reset();
    debug.clear();
    unmute();
}

void tearDown(void) {}

void test_missing_ports_do_nothing()
{
    input.feed("s\n");
    processSerial(nullptr, &input);
    processSerial(&debug, nullptr);
    TEST_ASSERT_EQUAL(0, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_EQUAL(2, (int)input.unread());
    input.reset(); // leave nothing behind for the next test
}

void test_line_ending_in_newline_is_run_once()
{
    input.feed("s\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(1, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_EQUAL_STRING("s", firmware_stubs::interpretedLines[0].c_str());
    TEST_ASSERT_EQUAL(1, firmware_stubs::appliedCommands);
}

void test_alarm_state_is_printed_after_a_text_command()
{
    input.feed("h\n");
    processSerial(&debug, &input);
    TEST_ASSERT_TRUE(debug.contains("Muted: NO"));
    TEST_ASSERT_TRUE(debug.contains("LVL: "));
}

void test_alarm_state_is_not_printed_after_a_json_command()
{
    firmware_stubs::nextResponseIsJson = true;
    input.feed("j\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(1, firmware_stubs::appliedCommands);
    TEST_ASSERT_FALSE(debug.contains("Muted:"));
}

void test_windows_line_ending_is_accepted()
{
    input.feed("u\r\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL_STRING("u", firmware_stubs::interpretedLines[0].c_str());
}

void test_carriage_return_inside_a_line_is_dropped()
{
    input.feed("a\r2Hello\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL_STRING("a2Hello", firmware_stubs::interpretedLines[0].c_str());
}

void test_empty_lines_are_ignored()
{
    input.feed("\n\r\n\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(0, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_EQUAL(0, firmware_stubs::appliedCommands);
    TEST_ASSERT_EQUAL(0, (int)input.unread());
}

void test_only_one_command_is_handled_per_call()
{
    input.feed("s\nu\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(1, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_EQUAL(2, (int)input.unread());

    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(2, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_EQUAL_STRING("u", firmware_stubs::interpretedLines[1].c_str());
}

void test_line_split_across_calls_is_joined()
{
    input.feed("a3Fi");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(0, (int)firmware_stubs::interpretedLines.size());

    input.feed("re\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(1, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_EQUAL_STRING("a3Fire", firmware_stubs::interpretedLines[0].c_str());
}

void test_longest_allowed_line_is_accepted_whole()
{
    const std::string line = "a1" + std::string(MAX_LINE - 2, 'x');
    input.feed(line + "\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(1, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_EQUAL(MAX_LINE, firmware_stubs::interpretedLines[0].size());
    TEST_ASSERT_EQUAL_STRING(line.c_str(), firmware_stubs::interpretedLines[0].c_str());
}

void test_too_long_line_is_dropped_with_an_error()
{
    input.feed(std::string(MAX_LINE + 1, 'x') + "\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(0, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_TRUE(debug.contains("bad format of command!"));
    TEST_ASSERT_EQUAL(1, firmware_stubs::audioCancels);

    // The leftover newline is an empty line and is ignored.
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(0, (int)firmware_stubs::interpretedLines.size());
}

void test_next_line_works_after_a_too_long_line()
{
    input.feed(std::string(MAX_LINE + 1, 'x') + "\n");
    processSerial(&debug, &input);
    processSerial(&debug, &input);

    input.feed("s\n");
    processSerial(&debug, &input);
    TEST_ASSERT_EQUAL(1, (int)firmware_stubs::interpretedLines.size());
    TEST_ASSERT_EQUAL_STRING("s", firmware_stubs::interpretedLines[0].c_str());
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_missing_ports_do_nothing);
    RUN_TEST(test_line_ending_in_newline_is_run_once);
    RUN_TEST(test_alarm_state_is_printed_after_a_text_command);
    RUN_TEST(test_alarm_state_is_not_printed_after_a_json_command);
    RUN_TEST(test_windows_line_ending_is_accepted);
    RUN_TEST(test_carriage_return_inside_a_line_is_dropped);
    RUN_TEST(test_empty_lines_are_ignored);
    RUN_TEST(test_only_one_command_is_handled_per_call);
    RUN_TEST(test_line_split_across_calls_is_joined);
    RUN_TEST(test_longest_allowed_line_is_accepted_whole);
    RUN_TEST(test_too_long_line_is_dropped_with_an_error);
    RUN_TEST(test_next_line_works_after_a_too_long_line);
    return UNITY_END();
}
