/*
  Laptop tests for the alarm state and mute logic in GPAD_API/alarm_api.cpp.

  The real firmware file is compiled against the Arduino stand-in in
  lib/mocking. Time is controlled with mock_clock, so mute timeouts are
  tested without waiting.

  Expected behaviour follows RegressionTesting/Firmware/Scope.md section 2:
  "Alarm replacement" and "Mute/unmute and timeout".
*/
#include <unity.h>
#include <string.h>
#include <string>

#include "Arduino.h"
#include "MockClock.h"
#include "alarm_api.h"
#include "gpad_utility.h"
#include "operator_settings.h"

static const unsigned long ONE_MINUTE_MS = 60000UL;

// Every test starts from a silent, unmuted device at time 1000 ms.
void setUp(void)
{
    mock_clock::setMillis(1000);
    unmute();
    alarm(silent, nullptr, nullptr);
}

void tearDown(void) {}

// Helper: alarm() takes a non-const char*, so copy the text first.
static int raiseAlarm(AlarmLevel level, const char *text, Stream *serial = nullptr)
{
    static char buffer[256];
    strncpy(buffer, text, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    return alarm(level, buffer, serial);
}

// ---------------------------------------------------------------------------
// Alarm state
// ---------------------------------------------------------------------------

void test_reset_state_is_silent_with_no_message()
{
    TEST_ASSERT_EQUAL(silent, getCurrentAlarmLevel());
    TEST_ASSERT_EQUAL_STRING("", getCurrentMessage());
    TEST_ASSERT_FALSE(isMuted());
}

void test_alarm_sets_level_and_message_and_returns_previous_level()
{
    TEST_ASSERT_EQUAL(silent, raiseAlarm(warning, "Pressure low"));
    TEST_ASSERT_EQUAL(warning, getCurrentAlarmLevel());
    TEST_ASSERT_EQUAL_STRING("Pressure low", getCurrentMessage());

    TEST_ASSERT_EQUAL(warning, raiseAlarm(panic, "Pressure lost"));
    TEST_ASSERT_EQUAL(panic, getCurrentAlarmLevel());
}

void test_every_level_from_silent_to_panic_is_accepted()
{
    for (int level = silent; level <= panic; ++level)
    {
        raiseAlarm(static_cast<AlarmLevel>(level), "level check");
        TEST_ASSERT_EQUAL(level, getCurrentAlarmLevel());
    }
}

void test_new_alarm_replaces_old_message_completely()
{
    raiseAlarm(critical, "A much longer first message");
    raiseAlarm(problem, "Short");

    TEST_ASSERT_EQUAL(problem, getCurrentAlarmLevel());
    TEST_ASSERT_EQUAL_STRING("Short", getCurrentMessage());
}

void test_null_message_clears_the_message()
{
    raiseAlarm(critical, "Something is wrong");
    alarm(informational, nullptr, nullptr);

    TEST_ASSERT_EQUAL(informational, getCurrentAlarmLevel());
    TEST_ASSERT_EQUAL_STRING("", getCurrentMessage());
}

void test_message_longer_than_80_characters_is_cut_to_80()
{
    const std::string longText(MAX_MSG_LEN + 20, 'x');
    raiseAlarm(warning, longText.c_str());

    TEST_ASSERT_EQUAL(MAX_MSG_LEN, strlen(getCurrentMessage()));
    TEST_ASSERT_EQUAL_STRING(longText.substr(0, MAX_MSG_LEN).c_str(), getCurrentMessage());
}

void test_invalid_level_is_rejected_and_state_is_unchanged()
{
    raiseAlarm(warning, "Keep me");
    Stream serial;

    TEST_ASSERT_EQUAL(-1, raiseAlarm(static_cast<AlarmLevel>(NUM_LEVELS), "Too high", &serial));
    TEST_ASSERT_EQUAL(-1, raiseAlarm(static_cast<AlarmLevel>(-1), "Too low", &serial));

    TEST_ASSERT_EQUAL(warning, getCurrentAlarmLevel());
    TEST_ASSERT_EQUAL_STRING("Keep me", getCurrentMessage());
    TEST_ASSERT_TRUE(serial.contains("Bad Level!"));
    TEST_ASSERT_TRUE(serial.contains("bad format of command!"));
}

void test_invalid_level_with_no_serial_port_does_not_crash()
{
    TEST_ASSERT_EQUAL(-1, raiseAlarm(static_cast<AlarmLevel>(NUM_LEVELS), "No port", nullptr));
    TEST_ASSERT_EQUAL(silent, getCurrentAlarmLevel());
}

void test_alarm_event_behaves_like_alarm()
{
    AlarmEvent event;
    event.lvl = critical;
    strncpy(event.msg, "From event", sizeof(event.msg));

    TEST_ASSERT_EQUAL(silent, alarm_event(event, nullptr));
    TEST_ASSERT_EQUAL(critical, getCurrentAlarmLevel());
    TEST_ASSERT_EQUAL_STRING("From event", getCurrentMessage());
}

void test_alarm_does_not_change_mute_state()
{
    setMuteTimeoutMinutes(OPERATOR_MUTE_TIMEOUT_INFINITE_MINUTES);
    raiseAlarm(panic, "Still muted");
    TEST_ASSERT_TRUE(isMuted());

    unmute();
    raiseAlarm(silent, "Still unmuted");
    TEST_ASSERT_FALSE(isMuted());
}

// ---------------------------------------------------------------------------
// Mute and unmute
// ---------------------------------------------------------------------------

void test_set_muted_and_toggle()
{
    setMuted(true);
    TEST_ASSERT_TRUE(isMuted());
    toggleMuted();
    TEST_ASSERT_FALSE(isMuted());
    toggleMuted();
    TEST_ASSERT_TRUE(isMuted());
}

// The `s` command and "mute forever" (0 minutes) never time out.
void test_mute_forever_stays_muted()
{
    setMuteTimeoutMinutes(OPERATOR_MUTE_TIMEOUT_INFINITE_MINUTES);
    TEST_ASSERT_TRUE(isMuted());

    mock_clock::advanceMillis(24UL * 60UL * ONE_MINUTE_MS);
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_TRUE(isMuted());
}

void test_unmute_works_after_mute_forever()
{
    setMuteTimeoutMinutes(OPERATOR_MUTE_TIMEOUT_INFINITE_MINUTES);
    unmute();
    TEST_ASSERT_FALSE(isMuted());
}

// ---------------------------------------------------------------------------
// Mute timeout
// ---------------------------------------------------------------------------

void test_timed_mute_ends_exactly_when_time_is_up()
{
    setMuteTimeoutMinutes(5);
    TEST_ASSERT_TRUE(isMuted());

    mock_clock::advanceMillis(5 * ONE_MINUTE_MS - 1);
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_TRUE(isMuted());

    mock_clock::advanceMillis(1);
    TEST_ASSERT_TRUE(serviceMuteTimeout());
    TEST_ASSERT_FALSE(isMuted());

    // Once it has ended, it does not fire again.
    mock_clock::advanceMillis(10 * ONE_MINUTE_MS);
    TEST_ASSERT_FALSE(serviceMuteTimeout());
}

void test_timed_mute_at_the_max_operator_setting()
{
    setMuteTimeoutMinutes(OPERATOR_MUTE_TIMEOUT_MAX_MINUTES);

    mock_clock::advanceMillis(OPERATOR_MUTE_TIMEOUT_MAX_MINUTES * ONE_MINUTE_MS - 1);
    TEST_ASSERT_FALSE(serviceMuteTimeout());

    mock_clock::advanceMillis(1);
    TEST_ASSERT_TRUE(serviceMuteTimeout());
    TEST_ASSERT_FALSE(isMuted());
}

void test_manual_unmute_cancels_the_timeout()
{
    setMuteTimeoutMinutes(5);
    unmute();
    TEST_ASSERT_FALSE(isMuted());

    // A later plain mute (e.g. the button toggle) must not be undone by the old timer.
    setMuted(true);
    mock_clock::advanceMillis(10 * ONE_MINUTE_MS);
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_TRUE(isMuted());
}

void test_muting_again_restarts_the_timer()
{
    setMuteTimeoutMinutes(5);
    mock_clock::advanceMillis(4 * ONE_MINUTE_MS);

    setMuteTimeoutMinutes(5);
    mock_clock::advanceMillis(1 * ONE_MINUTE_MS);
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_TRUE(isMuted());

    mock_clock::advanceMillis(4 * ONE_MINUTE_MS);
    TEST_ASSERT_TRUE(serviceMuteTimeout());
    TEST_ASSERT_FALSE(isMuted());
}

void test_mute_forever_after_timed_mute_cancels_the_timer()
{
    setMuteTimeoutMinutes(5);
    setMuteTimeoutMinutes(OPERATOR_MUTE_TIMEOUT_INFINITE_MINUTES);

    mock_clock::advanceMillis(10 * ONE_MINUTE_MS);
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_TRUE(isMuted());
}

// millis() wraps to 0 after about 49.7 days. A mute that spans the wrap must
// still end on time.
void test_timed_mute_ends_on_time_across_millis_rollover()
{
    const unsigned long nearWrap = 0xFFFFFFFFUL - 29999UL; // 30,000 ms before the wrap to 0
    mock_clock::setMillis(nearWrap);
    setMuteTimeoutMinutes(1);

    mock_clock::setMillis(29999UL); // 59,999 ms later, after the wrap
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_TRUE(isMuted());

    mock_clock::setMillis(30000UL); // exactly 1 minute later
    TEST_ASSERT_TRUE(serviceMuteTimeout());
    TEST_ASSERT_FALSE(isMuted());
}

// Very long timeouts are capped at half the millis() range (~24.8 days),
// the longest interval the rollover-safe check can measure.
void test_very_long_timeout_is_capped_at_the_safe_maximum()
{
    const unsigned long maxSafeMinutes = MILLIS_MAX_SAFE_INTERVAL_MS / ONE_MINUTE_MS;

    setMuteTimeoutMinutes(maxSafeMinutes * 10);

    mock_clock::advanceMillis(maxSafeMinutes * ONE_MINUTE_MS - 1);
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_TRUE(isMuted());

    mock_clock::advanceMillis(1);
    TEST_ASSERT_TRUE(serviceMuteTimeout());
    TEST_ASSERT_FALSE(isMuted());
}

void test_service_does_nothing_when_no_timeout_is_set()
{
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_FALSE(isMuted());

    setMuted(true);
    TEST_ASSERT_FALSE(serviceMuteTimeout());
    TEST_ASSERT_TRUE(isMuted());
}

int main(int argc, char **argv)
{
    UNITY_BEGIN();

    RUN_TEST(test_reset_state_is_silent_with_no_message);
    RUN_TEST(test_alarm_sets_level_and_message_and_returns_previous_level);
    RUN_TEST(test_every_level_from_silent_to_panic_is_accepted);
    RUN_TEST(test_new_alarm_replaces_old_message_completely);
    RUN_TEST(test_null_message_clears_the_message);
    RUN_TEST(test_message_longer_than_80_characters_is_cut_to_80);
    RUN_TEST(test_invalid_level_is_rejected_and_state_is_unchanged);
    RUN_TEST(test_invalid_level_with_no_serial_port_does_not_crash);
    RUN_TEST(test_alarm_event_behaves_like_alarm);
    RUN_TEST(test_alarm_does_not_change_mute_state);

    RUN_TEST(test_set_muted_and_toggle);
    RUN_TEST(test_mute_forever_stays_muted);
    RUN_TEST(test_unmute_works_after_mute_forever);

    RUN_TEST(test_timed_mute_ends_exactly_when_time_is_up);
    RUN_TEST(test_timed_mute_at_the_max_operator_setting);
    RUN_TEST(test_manual_unmute_cancels_the_timeout);
    RUN_TEST(test_muting_again_restarts_the_timer);
    RUN_TEST(test_mute_forever_after_timed_mute_cancels_the_timer);
    RUN_TEST(test_timed_mute_ends_on_time_across_millis_rollover);
    RUN_TEST(test_very_long_timeout_is_capped_at_the_safe_maximum);
    RUN_TEST(test_service_does_nothing_when_no_timeout_is_set);

    return UNITY_END();
}
