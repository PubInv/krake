/*
  Fake ESP32 WiFi for the native (laptop) test build only.

  Records every call the firmware makes (mode, begin, disconnect) in order, so
  tests can check what the firmware asked the radio to do. It also acts out a
  simple network: a connection only succeeds when the station (STA) side of
  the radio is switched on and the network name is in availableNetworks.
*/
#ifndef KRAKE_TEST_FAKE_WIFI_H
#define KRAKE_TEST_FAKE_WIFI_H

#include <functional>
#include <set>
#include <string>
#include <vector>

#include "Arduino.h"

typedef enum
{
    WIFI_MODE_NULL = 0,
    WIFI_MODE_STA,
    WIFI_MODE_AP,
    WIFI_MODE_APSTA,
    WIFI_MODE_MAX
} wifi_mode_t;

#define WIFI_OFF WIFI_MODE_NULL
#define WIFI_STA WIFI_MODE_STA
#define WIFI_AP WIFI_MODE_AP
#define WIFI_AP_STA WIFI_MODE_APSTA

typedef enum
{
    WL_IDLE_STATUS = 0,
    WL_CONNECTED = 3,
    WL_CONNECT_FAILED = 4,
    WL_DISCONNECTED = 6
} wl_status_t;

typedef enum
{
    ARDUINO_EVENT_WIFI_STA_GOT_IP = 7
} arduino_event_id_t;

typedef struct
{
} arduino_event_info_t;

class IPAddress
{
public:
    IPAddress() : bytes{0, 0, 0, 0} {}
    IPAddress(uint8_t a, uint8_t b, uint8_t c, uint8_t d) : bytes{a, b, c, d} {}

    bool operator==(const IPAddress &other) const { return memcmp(bytes, other.bytes, sizeof(bytes)) == 0; }
    bool operator!=(const IPAddress &other) const { return !(*this == other); }

    size_t printTo(Print &print) const
    {
        for (int i = 0; i < 4; ++i)
        {
            if (i > 0)
            {
                print.print('.');
            }
            print.print((unsigned int)bytes[i]);
        }
        return 0;
    }

private:
    uint8_t bytes[4];
};

static const IPAddress INADDR_NONE(0, 0, 0, 0);

class WiFiClass
{
public:
    // Test controls
    std::set<std::string> availableNetworks;
    std::vector<std::string> calls;

    void reset()
    {
        availableNetworks.clear();
        calls.clear();
        currentMode = WIFI_MODE_NULL;
        connected = false;
        connectedSsid.clear();
    }

    // The parts of the ESP32 WiFi API the firmware uses
    bool mode(wifi_mode_t newMode)
    {
        calls.push_back(std::string("mode:") + modeName(newMode));
        currentMode = newMode;
        if (!stationOn())
        {
            connected = false;
        }
        return true;
    }

    wifi_mode_t getMode() const { return currentMode; }

    wl_status_t begin(const char *ssid, const char *password)
    {
        (void)password;
        const std::string name = (ssid != nullptr) ? ssid : "";
        calls.push_back("begin:" + name);
        connected = stationOn() && availableNetworks.count(name) > 0;
        connectedSsid = connected ? name : "";
        return status();
    }

    wl_status_t status() const { return connected ? WL_CONNECTED : WL_DISCONNECTED; }

    bool disconnect(bool wifiOff = false, bool eraseAp = false)
    {
        (void)wifiOff;
        (void)eraseAp;
        calls.push_back("disconnect");
        connected = false;
        connectedSsid.clear();
        return true;
    }

    String SSID() const { return String(connectedSsid); }
    String psk() const { return String(); }
    IPAddress localIP() const { return connected ? IPAddress(192, 168, 1, 50) : INADDR_NONE; }
    IPAddress softAPIP() const { return accessPointOn() ? IPAddress(192, 168, 4, 1) : INADDR_NONE; }

    int onEvent(std::function<void(arduino_event_id_t, arduino_event_info_t)> callback, arduino_event_id_t event)
    {
        (void)callback;
        (void)event;
        return 0;
    }

    bool stationOn() const { return currentMode == WIFI_MODE_STA || currentMode == WIFI_MODE_APSTA; }
    bool accessPointOn() const { return currentMode == WIFI_MODE_AP || currentMode == WIFI_MODE_APSTA; }

    static const char *modeName(wifi_mode_t value)
    {
        switch (value)
        {
        case WIFI_MODE_STA:
            return "STA";
        case WIFI_MODE_AP:
            return "AP";
        case WIFI_MODE_APSTA:
            return "AP_STA";
        default:
            return "OFF";
        }
    }

private:
    wifi_mode_t currentMode = WIFI_MODE_NULL;
    bool connected = false;
    std::string connectedSsid;
};

#endif
