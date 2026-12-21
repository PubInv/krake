/*
  Fake MQTT client (PubSubClient) for the native (laptop) test build only.
  Records every publish in order. Tests choose whether the client is
  connected and whether the next publish fails.
*/
#ifndef KRAKE_TEST_FAKE_PUBSUBCLIENT_H
#define KRAKE_TEST_FAKE_PUBSUBCLIENT_H

#include <string>
#include <vector>

#include "Arduino.h"

class PubSubClient
{
public:
    struct Published
    {
        std::string topic;
        std::string payload;
        bool retain;
    };

    bool isConnected = true;
    int failNextPublishes = 0;
    std::vector<Published> published;

    bool connected() { return isConnected; }

    bool publish(const char *topic, const char *payload, bool retain)
    {
        if (failNextPublishes > 0)
        {
            failNextPublishes--;
            return false;
        }
        published.push_back({topic, payload, retain});
        return true;
    }
};

#endif
