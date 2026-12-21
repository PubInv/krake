/*
  Laptop tests for the saved operator settings in GPAD_API/operator_settings.cpp:
  volume, mute timeout and alarm repeat time.

  The real firmware file is compiled against the fake Preferences (saved
  settings) in lib/mocking, so no board is needed.

  What is checked: every value is kept inside its limits when it is saved,
  when it is read back, and when the fallback value is used. If the saved
  settings storage cannot be opened, the device still gets a safe value and
  the "operator preferences" setup error is raised.

  Limits come from operator_settings.h:
    volume        1..100 percent
    mute timeout  0..60 minutes (0 means "mute until unmuted")
    alarm repeat  1..300 seconds
*/
#include <unity.h>

#include "Arduino.h"
#include "Preferences.h"
#include "operator_settings.h"
#include "setup_status.h"

// Storage names used by operator_settings.cpp.
static const char *NAMESPACE = "operator";
static const char *KEY_VOLUME = "volume";
static const char *KEY_MUTE = "muteMinutes";
static const char *KEY_REPEAT = "repeatSec";

void setUp(void)
{
    mock_preferences::clearAll();
}

void tearDown(void) {}

// Helpers: write a raw value straight into storage, bypassing the firmware's
// limits, as if it was saved by an older or broken firmware.
static void storeRawUChar(const char *key, uint8_t value)
{
    Preferences prefs;
    prefs.begin(NAMESPACE, false);
    prefs.putUChar(key, value);
    prefs.end();
}

static void storeRawUShort(const char *key, uint16_t value)
{
    Preferences prefs;
    prefs.begin(NAMESPACE, false);
    prefs.putUShort(key, value);
    prefs.end();
}

static bool operatorStorageErrorRaised()
{
    return (setupErrorFlags() & SETUP_ERROR_OPERATOR_PREFERENCES) != 0;
}

// ---------------------------------------------------------------------------
// Volume (1..100 percent)
// ---------------------------------------------------------------------------

void test_volume_saved_value_is_read_back()
{
    TEST_ASSERT_TRUE(saveVolumeSetting(55));
    TEST_ASSERT_EQUAL(55, loadVolumeSetting(80));
}

void test_volume_limits_are_kept_when_saving()
{
    saveVolumeSetting(0);
    TEST_ASSERT_EQUAL(OPERATOR_VOLUME_MIN_PERCENT, loadVolumeSetting(80));

    saveVolumeSetting(-20);
    TEST_ASSERT_EQUAL(OPERATOR_VOLUME_MIN_PERCENT, loadVolumeSetting(80));

    saveVolumeSetting(150);
    TEST_ASSERT_EQUAL(OPERATOR_VOLUME_MAX_PERCENT, loadVolumeSetting(80));
}

void test_volume_edge_values_are_accepted()
{
    saveVolumeSetting(1);
    TEST_ASSERT_EQUAL(1, loadVolumeSetting(80));
    saveVolumeSetting(100);
    TEST_ASSERT_EQUAL(100, loadVolumeSetting(80));
}

void test_volume_fallback_used_when_nothing_saved()
{
    TEST_ASSERT_EQUAL(80, loadVolumeSetting(80));
}

void test_volume_fallback_is_kept_inside_limits()
{
    TEST_ASSERT_EQUAL(OPERATOR_VOLUME_MIN_PERCENT, loadVolumeSetting(0));
    TEST_ASSERT_EQUAL(OPERATOR_VOLUME_MAX_PERCENT, loadVolumeSetting(500));
}

void test_volume_bad_stored_value_is_kept_inside_limits()
{
    storeRawUChar(KEY_VOLUME, 200);
    TEST_ASSERT_EQUAL(OPERATOR_VOLUME_MAX_PERCENT, loadVolumeSetting(80));

    storeRawUChar(KEY_VOLUME, 0);
    TEST_ASSERT_EQUAL(OPERATOR_VOLUME_MIN_PERCENT, loadVolumeSetting(80));
}

// ---------------------------------------------------------------------------
// Mute timeout (0..60 minutes, 0 = mute until unmuted)
// ---------------------------------------------------------------------------

void test_mute_timeout_saved_value_is_read_back()
{
    TEST_ASSERT_TRUE(saveMuteTimeoutMinutesSetting(15));
    TEST_ASSERT_EQUAL(15, loadMuteTimeoutMinutesSetting(5));
}

void test_mute_timeout_zero_means_forever_and_is_kept()
{
    saveMuteTimeoutMinutesSetting(OPERATOR_MUTE_TIMEOUT_INFINITE_MINUTES);
    TEST_ASSERT_EQUAL(OPERATOR_MUTE_TIMEOUT_INFINITE_MINUTES, loadMuteTimeoutMinutesSetting(5));
}

void test_mute_timeout_limits_are_kept_when_saving()
{
    saveMuteTimeoutMinutesSetting(61);
    TEST_ASSERT_EQUAL(OPERATOR_MUTE_TIMEOUT_MAX_MINUTES, loadMuteTimeoutMinutesSetting(5));

    saveMuteTimeoutMinutesSetting(-1);
    TEST_ASSERT_EQUAL(OPERATOR_MUTE_TIMEOUT_MIN_MINUTES, loadMuteTimeoutMinutesSetting(5));
}

void test_mute_timeout_fallback_used_and_kept_inside_limits()
{
    TEST_ASSERT_EQUAL(5, loadMuteTimeoutMinutesSetting(5));
    TEST_ASSERT_EQUAL(OPERATOR_MUTE_TIMEOUT_MAX_MINUTES, loadMuteTimeoutMinutesSetting(999));
    TEST_ASSERT_EQUAL(OPERATOR_MUTE_TIMEOUT_MIN_MINUTES, loadMuteTimeoutMinutesSetting(-3));
}

void test_mute_timeout_bad_stored_value_is_kept_inside_limits()
{
    storeRawUChar(KEY_MUTE, 250);
    TEST_ASSERT_EQUAL(OPERATOR_MUTE_TIMEOUT_MAX_MINUTES, loadMuteTimeoutMinutesSetting(5));
}

// ---------------------------------------------------------------------------
// Alarm repeat (1..300 seconds)
// ---------------------------------------------------------------------------

void test_alarm_repeat_saved_value_is_read_back()
{
    TEST_ASSERT_TRUE(saveAlarmRepeatSecondsSetting(45));
    TEST_ASSERT_EQUAL(45, loadAlarmRepeatSecondsSetting(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS));
}

void test_alarm_repeat_above_255_survives_save_and_load()
{
    // Repeat time is stored in 2 bytes, so values above 255 must not wrap.
    saveAlarmRepeatSecondsSetting(300);
    TEST_ASSERT_EQUAL(300, loadAlarmRepeatSecondsSetting(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS));
    saveAlarmRepeatSecondsSetting(256);
    TEST_ASSERT_EQUAL(256, loadAlarmRepeatSecondsSetting(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS));
}

void test_alarm_repeat_limits_are_kept_when_saving()
{
    saveAlarmRepeatSecondsSetting(0);
    TEST_ASSERT_EQUAL(OPERATOR_ALARM_REPEAT_MIN_SECONDS, loadAlarmRepeatSecondsSetting(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS));

    saveAlarmRepeatSecondsSetting(301);
    TEST_ASSERT_EQUAL(OPERATOR_ALARM_REPEAT_MAX_SECONDS, loadAlarmRepeatSecondsSetting(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS));
}

void test_alarm_repeat_default_used_when_nothing_saved()
{
    TEST_ASSERT_EQUAL(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS,
                      loadAlarmRepeatSecondsSetting(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS));
    TEST_ASSERT_EQUAL(OPERATOR_ALARM_REPEAT_MAX_SECONDS, loadAlarmRepeatSecondsSetting(10000));
}

void test_alarm_repeat_bad_stored_value_is_kept_inside_limits()
{
    storeRawUShort(KEY_REPEAT, 5000);
    TEST_ASSERT_EQUAL(OPERATOR_ALARM_REPEAT_MAX_SECONDS, loadAlarmRepeatSecondsSetting(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS));
    storeRawUShort(KEY_REPEAT, 0);
    TEST_ASSERT_EQUAL(OPERATOR_ALARM_REPEAT_MIN_SECONDS, loadAlarmRepeatSecondsSetting(OPERATOR_ALARM_REPEAT_DEFAULT_SECONDS));
}

// ---------------------------------------------------------------------------
// Storage cannot be opened
// ---------------------------------------------------------------------------

void test_save_fails_and_raises_setup_error_when_storage_unavailable()
{
    mock_preferences::setBeginFails(true);
    TEST_ASSERT_FALSE(saveVolumeSetting(50));
    TEST_ASSERT_FALSE(saveMuteTimeoutMinutesSetting(10));
    TEST_ASSERT_FALSE(saveAlarmRepeatSecondsSetting(20));
    TEST_ASSERT_TRUE(operatorStorageErrorRaised());
}

void test_load_gives_safe_fallback_when_storage_unavailable()
{
    mock_preferences::setBeginFails(true);
    TEST_ASSERT_EQUAL(70, loadVolumeSetting(70));
    TEST_ASSERT_EQUAL(OPERATOR_VOLUME_MAX_PERCENT, loadVolumeSetting(500));
    TEST_ASSERT_EQUAL(OPERATOR_MUTE_TIMEOUT_MAX_MINUTES, loadMuteTimeoutMinutesSetting(90));
    TEST_ASSERT_EQUAL(OPERATOR_ALARM_REPEAT_MIN_SECONDS, loadAlarmRepeatSecondsSetting(0));
    TEST_ASSERT_TRUE(operatorStorageErrorRaised());
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_volume_saved_value_is_read_back);
    RUN_TEST(test_volume_limits_are_kept_when_saving);
    RUN_TEST(test_volume_edge_values_are_accepted);
    RUN_TEST(test_volume_fallback_used_when_nothing_saved);
    RUN_TEST(test_volume_fallback_is_kept_inside_limits);
    RUN_TEST(test_volume_bad_stored_value_is_kept_inside_limits);
    RUN_TEST(test_mute_timeout_saved_value_is_read_back);
    RUN_TEST(test_mute_timeout_zero_means_forever_and_is_kept);
    RUN_TEST(test_mute_timeout_limits_are_kept_when_saving);
    RUN_TEST(test_mute_timeout_fallback_used_and_kept_inside_limits);
    RUN_TEST(test_mute_timeout_bad_stored_value_is_kept_inside_limits);
    RUN_TEST(test_alarm_repeat_saved_value_is_read_back);
    RUN_TEST(test_alarm_repeat_above_255_survives_save_and_load);
    RUN_TEST(test_alarm_repeat_limits_are_kept_when_saving);
    RUN_TEST(test_alarm_repeat_default_used_when_nothing_saved);
    RUN_TEST(test_alarm_repeat_bad_stored_value_is_kept_inside_limits);
    RUN_TEST(test_save_fails_and_raises_setup_error_when_storage_unavailable);
    RUN_TEST(test_load_gives_safe_fallback_when_storage_unavailable);
    return UNITY_END();
}
