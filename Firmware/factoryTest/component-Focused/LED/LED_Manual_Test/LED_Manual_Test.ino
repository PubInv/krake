/*
 * Krake standalone LED diagnostic firmware - issue #622.
 * Version: v0.1.0 (2026-12-06).
 * Pin mapping follows PWA_REV2; LED5 (GPIO13) is internal and not visible.
 * DFPlayer BUSY is GPIO4 on PWA_REV2, not GPIO14.
 * Use only on a verified board with this mapping; remove SPI fixtures.
 */

constexpr char FIRMWARE_VERSION[] = "0.2.0";

#include <Arduino.h>
#include <ctype.h>
#include <string.h>

#include <Wire.h>
//#include <LiquidCrystal_I2C.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

// // I2C pin assignments
// #define I2C_SCL 22
// #define I2C_SDA 21

// // LCD I2C address and dimensions
// #define LCD_ADDRESS 0x38
// #define LCD_COLUMNS 16
// #define LCD_ROWS 2

// LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

// I2C pin assignments
#define I2C_SCL 22
#define I2C_SDA 21

#define LCD_COLUMNS 16
#define LCD_ROWS    2

//hd44780_I2Cexp lcd(0x38);

// Explicit PCF8574 configuration
hd44780_I2Cexp lcd(
    0x38,
    I2Cexp_PCF8574,
    0,                  // RS
    1,                  // RW
    2,                  // EN
    4, 5, 6, 7,         // DB4-DB7
    3,                  // Backlight P3
    HIGH                // Backlight active HIGH
);

constexpr uint8_t LED_COUNT = 6;
constexpr uint8_t LED_PINS[LED_COUNT] = { 12, 14, 27, 26, 25, 13 };
const char* const LED_NAMES[LED_COUNT] = {
  "LED0", "LED1", "LED2", "LED3", "LED4", "LED5 (internal, not visible)"
};
constexpr uint8_t ALL_MASK = (1U << LED_COUNT) - 1U;
uint8_t onMask = 0;

void printHelp() {
  Serial.print("\nFIRMWARE_VERSION: ");
  Serial.println(FIRMWARE_VERSION);
  Serial.println("Commands (send with Enter):");
  Serial.println("  LED 0 ON          - turn LED0 on");
  Serial.println("  LED 0 2 4 ON      - turn selected LEDs on");
  Serial.println("  LED 2 4 OFF       - turn selected LEDs off");
  Serial.println("  LED ALL ON        - turn all LEDs on");
  Serial.println("  LED ALL OFF       - turn all LEDs off");
  Serial.println("  LED STATUS        - report commanded states");
  Serial.println("  VERSION           - show firmware version");
  Serial.println("  HELP              - show this menu");
  Serial.println("  0-4 = external LEDs; 5 = internal LED (not visible)");
  Serial.println("States persist until another command or reset.");
}

void printStatus() {
  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    const uint8_t bit = 1U << i;
    Serial.print(LED_NAMES[i]);
    Serial.print(" (GPIO ");
    Serial.print(LED_PINS[i]);
    Serial.print("): ");
    Serial.println((onMask & bit) ? "ON" : "OFF");
  }
}

void applyMask(uint8_t mask, bool turnOn) {
  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    const uint8_t bit = 1U << i;
    if ((mask & bit) == 0) continue;
    digitalWrite(LED_PINS[i], turnOn ? HIGH : LOW);
    if (turnOn) onMask |= bit;
    else onMask &= ~bit;
  }
}

void handleLine(char* line) {
  for (char* p = line; *p; ++p) {
    *p = static_cast<char>(toupper(static_cast<unsigned char>(*p)));
  }
  char* save = nullptr;
  const char* delim = " \t";
  char* token = strtok_r(line, delim, &save);
  if (!token) return;
  if (strcmp(token, "HELP") == 0 && !strtok_r(nullptr, delim, &save)) {
    printHelp();
    return;
  }
  if (strcmp(token, "VERSION") == 0 && !strtok_r(nullptr, delim, &save)) {
    Serial.println(FIRMWARE_VERSION);
    return;
  }
  if (strcmp(token, "LED") != 0) {
    Serial.println("ERR: use HELP for commands.");
    return;
  }

  token = strtok_r(nullptr, delim, &save);
  if (token && strcmp(token, "STATUS") == 0) {
    if (strtok_r(nullptr, delim, &save)) {
      Serial.println("ERR: LED STATUS takes no arguments.");
      return;
    }
    printStatus();
    return;
  }

  uint8_t mask = 0;
  bool all = false;
  while (token && strcmp(token, "ON") != 0 && strcmp(token, "OFF") != 0) {
    if (strcmp(token, "ALL") == 0 && mask == 0 && !all) {
      all = true;
      mask = ALL_MASK;
    } else if (!all && token[0] >= '0' && token[0] <= '5' && token[1] == '\0') {
      mask |= 1U << (token[0] - '0');
    } else {
      Serial.println("ERR: select LED numbers 0-5 or ALL.");
      return;
    }
    token = strtok_r(nullptr, delim, &save);
  }
  if (!mask || !token || strtok_r(nullptr, delim, &save)) {
    Serial.println("ERR: expected LED <numbers|ALL> <ON|OFF>.");
    return;
  }
  applyMask(mask, strcmp(token, "ON") == 0);
  Serial.println("OK");
  printStatus();
}

void setup() {
  // Do not initialize SPI, LCD, Wi-Fi, audio or other peripherals.
  for (uint8_t i = 0; i < LED_COUNT; ++i) {
    digitalWrite(LED_PINS[i], LOW);
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  Serial.begin(115200);
  Serial.print("\nKrake manual LED test - issue #622 - v");
  Serial.println(FIRMWARE_VERSION);
  printHelp();
  printStatus();

  // // Initialize I2C
  // Wire.begin(I2C_SDA, I2C_SCL);

  // // Initialize LCD
  // lcd.init();

  // // Turn off backlight
  // lcd.noBacklight();

  // // Clear display
  // lcd.clear();

      // Initialize I2C
    Wire.begin(I2C_SDA, I2C_SCL);

    // Initialize LCD
    lcd.begin(LCD_COLUMNS, LCD_ROWS);

    // Turn off backlight
    lcd.noBacklight();

    // Clear display
    lcd.clear();
}

void loop() {
  static char line[96];
  static size_t used = 0;
  static bool discard = false;

  while (Serial.available()) {
    const int c = Serial.read();
    if (c < 0) break;
    if (c == '\r' || c == '\n') {
      if (discard) Serial.println("ERR: invalid or oversized line; no outputs changed.");
      else if (used) {
        line[used] = '\0';
        handleLine(line);
      }
      used = 0;
      discard = false;
    } else if (!discard) {
      if ((c < 32 && c != '\t') || c > 126 || used >= sizeof(line) - 1) {
        discard = true;
      } else {
        line[used++] = static_cast<char>(c);
      }
    }
  }
  delay(1);  // yield; does not affect the latched LED outputs
}
