#include <unity.h>
#include <string>
#include <cstring>
#include <vector>

#ifndef PIO_UNIT_TESTING
#define PIO_UNIT_TESTING
#endif

#include "GPAPMessage.h"
#include "MockPrint.h"

// Unity calls these around every test. Nothing to set up or tear down yet.
void setUp(void) {}
void tearDown(void) {}

class VectorMockPrint : public MockPrint
{
private:
    std::vector<char> contents;

public:
    std::size_t write(uint8_t character) override
    {
        this->contents.push_back(static_cast<char>(character));
        this->contents.shrink_to_fit();
        return 1;
    }

    const char *data()
    {
        return this->contents.data();
    }

    void clear()
    {
        this->contents.clear();
    }
};

struct AlarmMessageData final
{
    const gpap_message::alarm::AlarmMessage::Level alarmLevel;
    const std::string alarmContentStr;
    const std::string typeDesignatorStr;
    const std::string messageIdStr;

    AlarmMessageData(
        const gpap_message::alarm::AlarmMessage::Level alarmLevel,
        const std::string alarmContentStr,
        const std::string typeDesignatorStr,
        const std::string messageIdStr)
        : alarmLevel(alarmLevel),
          alarmContentStr(alarmContentStr),
          typeDesignatorStr(typeDesignatorStr),
          messageIdStr(messageIdStr) {}
};

void alarm_test_helper(const AlarmMessageData &alarmMessageData, const std::string &fullMessageString)
{
    using namespace gpap_message;

    const auto gpapMessage = GPAPMessage::deserialize(fullMessageString.c_str(), fullMessageString.length());
    const alarm::AlarmMessage &alarmMessage = gpapMessage.getAlarmMessage();

    TEST_ASSERT_EQUAL(MessageType::ALARM, gpapMessage.getMessageType());
    TEST_ASSERT_EQUAL(alarmMessageData.alarmLevel, alarmMessage.getAlarmLevel());

    auto printedData = VectorMockPrint();
    auto alarmContentBytesWritten = alarmMessage.getAlarmContent().printTo(printedData);

    // Have to add an additional 1 since AlarmContent handles printing the null terminator as well
    TEST_ASSERT_EQUAL(alarmMessageData.alarmContentStr.size() + 1, alarmContentBytesWritten);
    TEST_ASSERT_EQUAL(strcmp(alarmMessageData.alarmContentStr.c_str(), printedData.data()), 0);
    printedData.clear();

    if (alarmMessage.getTypeDesignator().state == alarm::PossibleParameter<alarm::AlarmTypeDesignator>::State::Some)
    {
        auto typeDesignatorBytesWritten = alarmMessage.getTypeDesignator().contents.printTo(printedData);
        // Have to add an additional 1 since AlarmContent handles printing the null terminator as well
        TEST_ASSERT_EQUAL(alarmMessageData.typeDesignatorStr.size() + 1, typeDesignatorBytesWritten);
        TEST_ASSERT_EQUAL(strcmp(alarmMessageData.typeDesignatorStr.c_str(), printedData.data()), 0);
        printedData.clear();
    }
    else
    {
        TEST_ASSERT_TRUE(alarmMessageData.typeDesignatorStr.empty());
    }

    if (alarmMessage.getMessageId().state == alarm::PossibleParameter<alarm::AlarmMessageId>::State::Some)
    {
        auto messageIdBytesWritten = alarmMessage.getMessageId().contents.printTo(printedData);
        TEST_ASSERT_EQUAL(alarmMessageData.messageIdStr.size() + 1, messageIdBytesWritten);
        TEST_ASSERT_EQUAL(strcmp(alarmMessageData.messageIdStr.c_str(), printedData.data()), 0);
    }
    else
    {
        TEST_ASSERT_TRUE(alarmMessageData.messageIdStr.empty());
    }
}

void test_alarm_message_order_content_designator_id()
{
    static const std::string alarmMessageStr = "a5Test message[444]{a4ab}";
    static const std::string alarmContentStr = "Test message";
    static const std::string typeDesignatorStr = "444";
    static const std::string messageIdStr = "a4ab";

    const auto alarmData = AlarmMessageData(
        gpap_message::alarm::AlarmMessage::Level::Level5,
        alarmContentStr,
        typeDesignatorStr,
        messageIdStr);

    alarm_test_helper(alarmData, alarmMessageStr);
}

void test_alarm_message_order_designator_content_id()
{
    static const std::string alarmMessageStr = "a2[432]Testing more messages{abcdef}";
    static const std::string alarmContentStr = "Testing more messages";
    static const std::string typeDesignatorStr = "432";
    static const std::string messageIdStr = "abcdef";

    const auto alarmData = AlarmMessageData(
        gpap_message::alarm::AlarmMessage::Level::Level2,
        alarmContentStr,
        typeDesignatorStr,
        messageIdStr);

    alarm_test_helper(alarmData, alarmMessageStr);
}

void test_alarm_message_only_content()
{
    static const std::string alarmMessageStr = "a0Content only alarm";
    static const std::string alarmContentStr = "Content only alarm";
    static const std::string typeDesignatorStr = "";
    static const std::string messageIdStr = "";

    const auto alarmData = AlarmMessageData(
        gpap_message::alarm::AlarmMessage::Level::Level0,
        alarmContentStr,
        typeDesignatorStr,
        messageIdStr);

    alarm_test_helper(alarmData, alarmMessageStr);
}

void test_alarm_message_only_id()
{
    static const std::string alarmMessageStr = "a1{98765}";
    static const std::string alarmContentStr = "";
    static const std::string typeDesignatorStr = "";
    static const std::string messageIdStr = "98765";

    const auto alarmData = AlarmMessageData(
        gpap_message::alarm::AlarmMessage::Level::Level1,
        alarmContentStr,
        typeDesignatorStr,
        messageIdStr);

    alarm_test_helper(alarmData, alarmMessageStr);
}

void test_alarm_message_only_type_designator()
{
    static const std::string alarmMessageStr = "a3[000]";
    static const std::string alarmContentStr = "";
    static const std::string typeDesignatorStr = "000";
    static const std::string messageIdStr = "";

    const auto alarmData = AlarmMessageData(
        gpap_message::alarm::AlarmMessage::Level::Level3,
        alarmContentStr,
        typeDesignatorStr,
        messageIdStr);

    alarm_test_helper(alarmData, alarmMessageStr);
}

// ---------------------------------------------------------------------------
// Alarm boundaries
// ---------------------------------------------------------------------------

void test_alarm_message_level4()
{
    const auto alarmData = AlarmMessageData(
        gpap_message::alarm::AlarmMessage::Level::Level4, "Level four", "", "");

    alarm_test_helper(alarmData, "a4Level four");
}

void test_alarm_message_content_at_max_length()
{
    // AlarmContent::MAX_LENGTH is 80 characters.
    const std::string content(gpap_message::alarm::AlarmContent::MAX_LENGTH, 'x');
    const auto alarmData = AlarmMessageData(
        gpap_message::alarm::AlarmMessage::Level::Level2, content, "", "");

    alarm_test_helper(alarmData, "a2" + content);
}

void test_alarm_message_id_at_max_length()
{
    // AlarmMessageId::MAX_LENGTH is 10 hex characters.
    const std::string id(gpap_message::alarm::AlarmMessageId::MAX_LENGTH, 'f');
    const auto alarmData = AlarmMessageData(
        gpap_message::alarm::AlarmMessage::Level::Level1, "", "", id);

    alarm_test_helper(alarmData, "a1{" + id + "}");
}

// ---------------------------------------------------------------------------
// Other message types
// ---------------------------------------------------------------------------

static gpap_message::MessageType typeOf(const std::string &message)
{
    return gpap_message::GPAPMessage::deserialize(message.c_str(), message.length()).getMessageType();
}

void test_mute_message()
{
    TEST_ASSERT_EQUAL(gpap_message::MessageType::MUTE, typeOf("s"));
}

void test_unmute_message()
{
    TEST_ASSERT_EQUAL(gpap_message::MessageType::UNMUTE, typeOf("u"));
}

void test_help_message()
{
    TEST_ASSERT_EQUAL(gpap_message::MessageType::HELP, typeOf("h"));
}

void test_info_message()
{
    TEST_ASSERT_EQUAL(gpap_message::MessageType::INFO, typeOf("i"));
}

// ---------------------------------------------------------------------------
// Malformed input: every case must come back as INVALID
// ---------------------------------------------------------------------------

static void assert_invalid(const std::string &message)
{
    TEST_ASSERT_EQUAL_MESSAGE(gpap_message::MessageType::INVALID, typeOf(message), message.c_str());
}

void test_invalid_empty_and_null_buffer()
{
    TEST_ASSERT_EQUAL(gpap_message::MessageType::INVALID,
                      gpap_message::GPAPMessage::deserialize(nullptr, 5).getMessageType());
    TEST_ASSERT_EQUAL(gpap_message::MessageType::INVALID,
                      gpap_message::GPAPMessage::deserialize("a1", 0).getMessageType());
}

void test_invalid_unknown_message_type()
{
    assert_invalid("x");
    assert_invalid("zSomething");
    assert_invalid(" a1leading space");
}

void test_invalid_alarm_without_level()
{
    assert_invalid("a");
}

void test_invalid_alarm_level_out_of_range()
{
    assert_invalid("a6Too high");
    assert_invalid("a9");
    assert_invalid("a/Below zero");
    assert_invalid("aXNot a digit");
}

void test_invalid_alarm_content_too_long()
{
    const std::string content(gpap_message::alarm::AlarmContent::MAX_LENGTH + 1, 'x');
    assert_invalid("a2" + content);
}

void test_invalid_alarm_id()
{
    const std::string tooLong(gpap_message::alarm::AlarmMessageId::MAX_LENGTH + 1, 'f');
    assert_invalid("a1{" + tooLong + "}");
    assert_invalid("a1{xyz}");  // not hex
    assert_invalid("a1{abc");   // no closing brace
    assert_invalid("a1{1}{2}"); // two ids
}

void test_invalid_alarm_type_designator()
{
    assert_invalid("a1[12]");      // must be exactly 3 digits
    assert_invalid("a1[1234]");    // must be exactly 3 digits
    assert_invalid("a1[12a]");     // digits only
    assert_invalid("a1[123");      // no closing bracket
    assert_invalid("a1[123][456]"); // two designators
}

void test_invalid_alarm_stray_or_split_content()
{
    assert_invalid("a1hello]");     // closing bracket with no opening one
    assert_invalid("a1hello}");     // closing brace with no opening one
    assert_invalid("a1ab{1}cd");    // content split in two by the id
}

int main(int argc, char **argv)
{
    UNITY_BEGIN();

    RUN_TEST(test_alarm_message_order_content_designator_id);
    RUN_TEST(test_alarm_message_order_designator_content_id);
    RUN_TEST(test_alarm_message_only_content);
    RUN_TEST(test_alarm_message_only_id);
    RUN_TEST(test_alarm_message_only_type_designator);
    RUN_TEST(test_alarm_message_level4);
    RUN_TEST(test_alarm_message_content_at_max_length);
    RUN_TEST(test_alarm_message_id_at_max_length);

    RUN_TEST(test_mute_message);
    RUN_TEST(test_unmute_message);
    RUN_TEST(test_help_message);
    RUN_TEST(test_info_message);

    RUN_TEST(test_invalid_empty_and_null_buffer);
    RUN_TEST(test_invalid_unknown_message_type);
    RUN_TEST(test_invalid_alarm_without_level);
    RUN_TEST(test_invalid_alarm_level_out_of_range);
    RUN_TEST(test_invalid_alarm_content_too_long);
    RUN_TEST(test_invalid_alarm_id);
    RUN_TEST(test_invalid_alarm_type_designator);
    RUN_TEST(test_invalid_alarm_stray_or_split_content);

    return UNITY_END();
}
