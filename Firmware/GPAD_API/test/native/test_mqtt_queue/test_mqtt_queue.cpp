/*
  Laptop tests for the outgoing MQTT queue in GPAD_API/mqtt_handler.cpp.

  The Krake does not send MQTT messages straight away. It puts them in a
  small queue (8 slots) and sends one per main-loop pass once the broker is
  connected. Every message is also copied to the SPI port, even when Wi-Fi
  is down or the queue is full, so a wired listener never misses one.

  The MQTT client is the fake PubSubClient in lib/mocking. The SPI copy goes
  to a stand-in that records each message (lib/mocking/FirmwareStubs).

  Incoming MQTT messages are run by interpretBuffer() in GPAD_HAL.cpp, the
  same path as serial commands. That file is not built on a laptop yet, so
  incoming handling is covered by the GPAP parser tests and the board
  checklist instead.
*/
#include <unity.h>
#include <string>

#include "Arduino.h"
#include "FirmwareStubs.h"
#include "PubSubClient.h"
#include "mqtt_handler.h"

static const int QUEUE_SLOTS = 8;      // MQTT_QUEUE_SIZE in mqtt_handler.cpp
static const size_t TOPIC_MAX = 95;    // PendingMqtt::topic is 96 bytes
static const size_t PAYLOAD_MAX = 127; // PendingMqtt::payload is 128 bytes

static PubSubClient client;

// The queue lives inside mqtt_handler.cpp and has no reset, so each test
// starts by sending everything that is still waiting.
static void drainQueue()
{
    PubSubClient drain;
    for (int i = 0; i < QUEUE_SLOTS * 2; i++)
    {
        serviceMqttQueue(&drain);
    }
}

void setUp(void)
{
    drainQueue();
    client = PubSubClient();
    firmware_stubs::reset();
}

void tearDown(void) {}

// ---------------------------------------------------------------------------
// Adding to the queue
// ---------------------------------------------------------------------------

void test_missing_topic_or_payload_is_rejected()
{
    TEST_ASSERT_FALSE(queueMqtt(nullptr, "x"));
    TEST_ASSERT_FALSE(queueMqtt("krake/a", nullptr));
    TEST_ASSERT_FALSE(queueMqtt("", "x"));
    TEST_ASSERT_EQUAL(0, (int)firmware_stubs::spiMirrorCalls.size());
}

void test_empty_payload_is_allowed()
{
    TEST_ASSERT_TRUE(queueMqtt("krake/a", ""));
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(1, (int)client.published.size());
    TEST_ASSERT_EQUAL_STRING("", client.published[0].payload.c_str());
}

void test_queue_holds_eight_messages_then_reports_full()
{
    for (int i = 0; i < QUEUE_SLOTS; i++)
    {
        TEST_ASSERT_TRUE(queueMqtt("krake/a", "x"));
    }
    TEST_ASSERT_FALSE(queueMqtt("krake/a", "one too many"));
}

void test_every_message_is_copied_to_spi_even_when_queue_is_full()
{
    for (int i = 0; i < QUEUE_SLOTS + 2; i++)
    {
        queueMqtt("krake/a", "x", i == 0);
    }
    TEST_ASSERT_EQUAL(QUEUE_SLOTS + 2, (int)firmware_stubs::spiMirrorCalls.size());
    TEST_ASSERT_TRUE(firmware_stubs::spiMirrorCalls[0].retain);
    TEST_ASSERT_EQUAL_STRING("krake/a", firmware_stubs::spiMirrorCalls[0].topic.c_str());
}

void test_long_topic_and_payload_are_cut_to_fit()
{
    const std::string topic(TOPIC_MAX + 20, 't');
    const std::string payload(PAYLOAD_MAX + 20, 'p');
    TEST_ASSERT_TRUE(queueMqtt(topic.c_str(), payload.c_str()));
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(TOPIC_MAX, client.published[0].topic.size());
    TEST_ASSERT_EQUAL(PAYLOAD_MAX, client.published[0].payload.size());
}

// ---------------------------------------------------------------------------
// Sending from the queue
// ---------------------------------------------------------------------------

void test_nothing_is_sent_while_broker_is_disconnected()
{
    queueMqtt("krake/a", "hello");
    client.isConnected = false;
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(0, (int)client.published.size());

    client.isConnected = true;
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(1, (int)client.published.size());
    TEST_ASSERT_EQUAL_STRING("hello", client.published[0].payload.c_str());
}

void test_missing_client_does_not_crash_or_lose_messages()
{
    queueMqtt("krake/a", "kept");
    serviceMqttQueue(nullptr);
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(1, (int)client.published.size());
}

void test_one_message_is_sent_per_call_in_order()
{
    queueMqtt("krake/a", "first");
    queueMqtt("krake/b", "second");
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(1, (int)client.published.size());
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(2, (int)client.published.size());
    TEST_ASSERT_EQUAL_STRING("first", client.published[0].payload.c_str());
    TEST_ASSERT_EQUAL_STRING("krake/b", client.published[1].topic.c_str());
}

void test_failed_send_is_retried_next_time()
{
    queueMqtt("krake/a", "retry me");
    client.failNextPublishes = 1;
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(0, (int)client.published.size());
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(1, (int)client.published.size());
    TEST_ASSERT_EQUAL_STRING("retry me", client.published[0].payload.c_str());
}

void test_retain_flag_is_passed_to_the_broker()
{
    queueMqtt("krake/a", "kept by broker", true);
    serviceMqttQueue(&client);
    TEST_ASSERT_TRUE(client.published[0].retain);
}

void test_freed_slot_can_be_used_again()
{
    for (int i = 0; i < QUEUE_SLOTS; i++)
    {
        queueMqtt("krake/a", "x");
    }
    serviceMqttQueue(&client);
    TEST_ASSERT_TRUE(queueMqtt("krake/a", "fits now"));
}

// ---------------------------------------------------------------------------
// Acknowledgements and GPAP responses
// ---------------------------------------------------------------------------

void test_ack_is_queued_on_the_ack_topic()
{
    TEST_ASSERT_TRUE(publishAck(&client, "ok"));
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL_STRING("KRAKE_TEST_ACK", client.published[0].topic.c_str());
    TEST_ASSERT_EQUAL_STRING("ok", client.published[0].payload.c_str());
}

void test_ack_without_message_is_rejected()
{
    TEST_ASSERT_FALSE(publishAck(&client, nullptr));
}

void test_gpap_response_with_alarm_id()
{
    TEST_ASSERT_TRUE(publishGPAPResponse(&client, "a", "42"));
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL_STRING("KRAKE_TEST_ACK", client.published[0].topic.c_str());
    TEST_ASSERT_EQUAL_STRING("oa{42}", client.published[0].payload.c_str());
}

void test_gpap_response_without_alarm_id()
{
    publishGPAPResponse(&client, "s", nullptr);
    publishGPAPResponse(&client, "u", "");
    serviceMqttQueue(&client);
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL_STRING("os", client.published[0].payload.c_str());
    TEST_ASSERT_EQUAL_STRING("ou", client.published[1].payload.c_str());
}

void test_gpap_response_needs_client_and_type()
{
    TEST_ASSERT_FALSE(publishGPAPResponse(nullptr, "a", "1"));
    TEST_ASSERT_FALSE(publishGPAPResponse(&client, nullptr, "1"));
}

void test_gpap_response_with_very_long_id_does_not_overflow()
{
    // The response is built in a 32-byte buffer. A long id is cut short
    // (the closing brace is lost) instead of writing past the buffer.
    const std::string longId(40, '9');
    TEST_ASSERT_TRUE(publishGPAPResponse(&client, "a", longId.c_str()));
    serviceMqttQueue(&client);
    TEST_ASSERT_EQUAL(31, (int)client.published[0].payload.size());
    TEST_ASSERT_EQUAL('9', client.published[0].payload.back());
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_missing_topic_or_payload_is_rejected);
    RUN_TEST(test_empty_payload_is_allowed);
    RUN_TEST(test_queue_holds_eight_messages_then_reports_full);
    RUN_TEST(test_every_message_is_copied_to_spi_even_when_queue_is_full);
    RUN_TEST(test_long_topic_and_payload_are_cut_to_fit);
    RUN_TEST(test_nothing_is_sent_while_broker_is_disconnected);
    RUN_TEST(test_missing_client_does_not_crash_or_lose_messages);
    RUN_TEST(test_one_message_is_sent_per_call_in_order);
    RUN_TEST(test_failed_send_is_retried_next_time);
    RUN_TEST(test_retain_flag_is_passed_to_the_broker);
    RUN_TEST(test_freed_slot_can_be_used_again);
    RUN_TEST(test_ack_is_queued_on_the_ack_topic);
    RUN_TEST(test_ack_without_message_is_rejected);
    RUN_TEST(test_gpap_response_with_alarm_id);
    RUN_TEST(test_gpap_response_without_alarm_id);
    RUN_TEST(test_gpap_response_needs_client_and_type);
    RUN_TEST(test_gpap_response_with_very_long_id_does_not_overflow);
    return UNITY_END();
}
