/*
  Fake WiFiManager library for the native (laptop) test build only.
  The setup portal never runs on a laptop: autoConnect() just reports failure.
*/
#ifndef KRAKE_TEST_FAKE_WIFIMANAGER_H
#define KRAKE_TEST_FAKE_WIFIMANAGER_H

#include <functional>

class WiFiManager
{
public:
    void setConfigPortalTimeout(unsigned long seconds) { (void)seconds; }
    void setSaveConfigCallback(std::function<void()> callback) { (void)callback; }
    void setAPCallback(std::function<void(WiFiManager *)> callback) { (void)callback; }
    bool autoConnect(const char *accessPointName)
    {
        (void)accessPointName;
        return false;
    }
    void resetSettings() {}
};

#endif
