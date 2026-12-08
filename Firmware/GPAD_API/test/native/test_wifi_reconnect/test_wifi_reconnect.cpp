/*
  Laptop tests for reconnecting to saved Wi-Fi networks
  (WifiOTA::Manager::connectSavedCredentials in GPAD_API/WiFiManagerOTA.cpp).

  Regression tests for issue #606: after a Wi-Fi outage of about 2 minutes the
  Krake went into its setup hotspot (AP mode) and never joined the network
  again, even after the network came back.

  The real firmware file is compiled against fakes in lib/mocking:
  - WiFi.h records each call (mode, begin, disconnect) and only connects when
    the station side of the radio is on and the network is available.
  - Preferences.h keeps the saved networks in memory.
  - delay() moves a fake clock, so connection timeouts take no real time.

  Known bug: the #606 fix is on branch 606/firmware-reconnect-wifi-after-outage
  and is not merged yet. Until it is, the tests marked "#606" are skipped and
  show as IGNORED in the results. Once the fix is merged, set FIX_606_MERGED
  to 1 below (or delete the flag) so they run on every PR.
*/
#include <unity.h>
#include <string>
#include <vector>

#include "Arduino.h"
#include "MockClock.h"
#include "Preferences.h"
#include "WiFi.h"
#include "WiFiManagerOTA.h"

#ifndef FIX_606_MERGED
#define FIX_606_MERGED 0
#endif

#define SKIP_UNTIL_606_FIX_MERGED()                                                        \
    do                                                                                     \
    {                                                                                      \
        if (!FIX_606_MERGED)                                                               \
        {                                                                                  \
            TEST_IGNORE_MESSAGE("Known bug #606: waiting for the fix branch to be merged"); \
        }                                                                                  \
    } while (0)

static const unsigned long RETRY_BUDGET_MS = 15000;

static WiFiClass fakeWifi;
static Print serialLog;

void setUp(void)
{
    mock_preferences::clearAll();
    mock_clock::setMillis(1000);
    fakeWifi.reset();
    serialLog.clear();
}

void tearDown(void) {}

// --- helpers ---------------------------------------------------------------

static int countCalls(const std::string &prefix)
{
    int count = 0;
    for (const auto &call : fakeWifi.calls)
    {
        if (call.compare(0, prefix.size(), prefix) == 0)
        {
            ++count;
        }
    }
    return count;
}

// Every connection attempt (begin) must come straight after the radio was set
// to AP + station mode, so the station side is on and the hotspot stays up.
static void assertEveryAttemptTurnsStationOnFirst()
{
    TEST_ASSERT_TRUE_MESSAGE(countCalls("begin:") > 0, "expected at least one connection attempt");
    for (size_t i = 0; i < fakeWifi.calls.size(); ++i)
    {
        if (fakeWifi.calls[i].compare(0, 6, "begin:") == 0)
        {
            TEST_ASSERT_TRUE_MESSAGE(i > 0, "connection attempt made before any mode was set");
            TEST_ASSERT_EQUAL_STRING("mode:AP_STA", fakeWifi.calls[i - 1].c_str());
        }
    }
}

// Puts the radio in hotspot-only mode, as it is after the device gives up on
// the network and starts its setup portal. Clears the call record.
static void startInHotspotMode()
{
    fakeWifi.mode(WIFI_AP);
    fakeWifi.calls.clear();
}

// --- behaviour that already works on main -----------------------------------

void test_no_saved_networks_means_no_attempt(void)
{
    WifiOTA::Manager manager(fakeWifi, serialLog);

    TEST_ASSERT_FALSE(manager.connectSavedCredentials(RETRY_BUDGET_MS));
    TEST_ASSERT_EQUAL(0, countCalls("begin:"));
}

void test_connects_to_saved_network_in_normal_mode(void)
{
    WifiOTA::Manager manager(fakeWifi, serialLog);
    TEST_ASSERT_TRUE(manager.saveCredentials("HomeNet", "secret123"));
    fakeWifi.mode(WIFI_STA);
    fakeWifi.availableNetworks.insert("HomeNet");

    TEST_ASSERT_TRUE(manager.connectSavedCredentials(RETRY_BUDGET_MS));
    TEST_ASSERT_EQUAL(WL_CONNECTED, fakeWifi.status());
    TEST_ASSERT_TRUE(serialLog.contains("Connected using stored WiFi credentials."));
}

void test_failed_attempt_disconnects_and_reports(void)
{
    WifiOTA::Manager manager(fakeWifi, serialLog);
    TEST_ASSERT_TRUE(manager.saveCredentials("HomeNet", "secret123"));
    fakeWifi.mode(WIFI_STA);
    // Network is down: nothing in availableNetworks.

    TEST_ASSERT_FALSE(manager.connectSavedCredentials(RETRY_BUDGET_MS));
    TEST_ASSERT_EQUAL(1, countCalls("begin:HomeNet"));
    TEST_ASSERT_EQUAL(1, countCalls("disconnect"));
    TEST_ASSERT_TRUE(serialLog.contains("Stored WiFi credentials failed to connect."));
}

void test_tries_each_saved_network_newest_first(void)
{
    WifiOTA::Manager manager(fakeWifi, serialLog);
    TEST_ASSERT_TRUE(manager.saveCredentials("OldNet", "secret123"));
    TEST_ASSERT_TRUE(manager.saveCredentials("NewNet", "secret456"));
    fakeWifi.mode(WIFI_STA);
    fakeWifi.availableNetworks.insert("OldNet"); // only the older one is up
    fakeWifi.calls.clear();

    TEST_ASSERT_TRUE(manager.connectSavedCredentials(RETRY_BUDGET_MS));

    std::vector<std::string> attempts;
    for (const auto &call : fakeWifi.calls)
    {
        if (call.compare(0, 6, "begin:") == 0)
        {
            attempts.push_back(call);
        }
    }
    TEST_ASSERT_EQUAL(2, (int)attempts.size());
    TEST_ASSERT_EQUAL_STRING("begin:NewNet", attempts[0].c_str());
    TEST_ASSERT_EQUAL_STRING("begin:OldNet", attempts[1].c_str());
}

void test_retry_stops_when_time_budget_is_used(void)
{
    WifiOTA::Manager manager(fakeWifi, serialLog);
    TEST_ASSERT_TRUE(manager.saveCredentials("NetA", "secret123"));
    TEST_ASSERT_TRUE(manager.saveCredentials("NetB", "secret123"));
    TEST_ASSERT_TRUE(manager.saveCredentials("NetC", "secret123"));
    fakeWifi.mode(WIFI_STA);
    // None of the networks is up. Each attempt may take up to 5 s, so a 6 s
    // budget allows one full attempt and one short one, then stops.

    TEST_ASSERT_FALSE(manager.connectSavedCredentials(6000));
    TEST_ASSERT_EQUAL(2, countCalls("begin:"));
    TEST_ASSERT_TRUE(serialLog.contains("Stored WiFi retry budget exhausted."));
}

// --- #606: reconnect while the setup hotspot is running ----------------------

void test_606_retry_turns_station_on_before_connecting(void)
{
    SKIP_UNTIL_606_FIX_MERGED();
    WifiOTA::Manager manager(fakeWifi, serialLog);
    TEST_ASSERT_TRUE(manager.saveCredentials("HomeNet", "secret123"));
    startInHotspotMode();
    fakeWifi.availableNetworks.insert("HomeNet");

    manager.connectSavedCredentials(RETRY_BUDGET_MS);

    assertEveryAttemptTurnsStationOnFirst();
}

void test_606_reconnects_when_network_comes_back(void)
{
    SKIP_UNTIL_606_FIX_MERGED();
    WifiOTA::Manager manager(fakeWifi, serialLog);
    TEST_ASSERT_TRUE(manager.saveCredentials("HomeNet", "secret123"));
    startInHotspotMode();

    // Network still down: the retry fails, but the hotspot must stay up.
    TEST_ASSERT_FALSE(manager.connectSavedCredentials(RETRY_BUDGET_MS));
    TEST_ASSERT_TRUE_MESSAGE(fakeWifi.accessPointOn(), "setup hotspot was switched off");

    // About 2 minutes later the network is back: the next retry must connect.
    mock_clock::advanceMillis(2UL * 60UL * 1000UL);
    fakeWifi.availableNetworks.insert("HomeNet");
    TEST_ASSERT_TRUE(manager.connectSavedCredentials(RETRY_BUDGET_MS));
    TEST_ASSERT_EQUAL(WL_CONNECTED, fakeWifi.status());
}

void test_606_every_saved_network_attempt_turns_station_on(void)
{
    SKIP_UNTIL_606_FIX_MERGED();
    WifiOTA::Manager manager(fakeWifi, serialLog);
    TEST_ASSERT_TRUE(manager.saveCredentials("OldNet", "secret123"));
    TEST_ASSERT_TRUE(manager.saveCredentials("NewNet", "secret456"));
    startInHotspotMode();
    // Both networks down: every attempt fails, and each one must still
    // switch the station on first and keep the hotspot up.

    TEST_ASSERT_FALSE(manager.connectSavedCredentials(RETRY_BUDGET_MS));
    TEST_ASSERT_EQUAL(2, countCalls("begin:"));
    assertEveryAttemptTurnsStationOnFirst();
    TEST_ASSERT_TRUE_MESSAGE(fakeWifi.accessPointOn(), "setup hotspot was switched off");
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_no_saved_networks_means_no_attempt);
    RUN_TEST(test_connects_to_saved_network_in_normal_mode);
    RUN_TEST(test_failed_attempt_disconnects_and_reports);
    RUN_TEST(test_tries_each_saved_network_newest_first);
    RUN_TEST(test_retry_stops_when_time_budget_is_used);
    RUN_TEST(test_606_retry_turns_station_on_before_connecting);
    RUN_TEST(test_606_reconnects_when_network_comes_back);
    RUN_TEST(test_606_every_saved_network_attempt_turns_station_on);
    return UNITY_END();
}
