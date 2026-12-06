/*
 * Krake standalone LED diagnostic firmware - issue #622.
 * Pin mapping follows PWA_REV2 and GPAD_HAL: Light0-Light4.
 * DFPlayer BUSY is GPIO4 on PWA_REV2, not GPIO14.
 * Use only on a verified board with this mapping; remove SPI fixtures.
 */
#include <Arduino.h>
#include <ctype.h>
#include <string.h>

constexpr uint8_t LED_COUNT = 5;
constexpr uint8_t LED_PINS[LED_COUNT] = {12, 14, 27, 26, 25};
const char* const LED_NAMES[LED_COUNT] = {
  "Light0", "Light1", "Light2", "Light3", "Light4"
};
constexpr uint8_t ALL_MASK = (1U << LED_COUNT) - 1U;
uint8_t onMask = 0;

void printHelp() {
  Serial.println("Commands (send with Enter):");
  Serial.println("  LED 0 ON          - turn Light0 on");
  Serial.println("  LED 0 2 4 ON      - turn selected outputs on");
  Serial.println("  LED 2 4 OFF       - turn selected outputs off");
  Serial.println("  LED ALL ON        - turn all controllable outputs on");
  Serial.println("  LED ALL OFF       - turn all controllable outputs off");
  Serial.println("  LED STATUS        - report commanded states");
  Serial.println("  HELP              - show this menu");
  Serial.println("  0-4 = Light0-Light4 (five alarm LEDs)");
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
    } else if (!all && token[0] >= '0' && token[0] <= '4' && token[1] == '\0') {
      mask |= 1U << (token[0] - '0');
    } else {
      Serial.println("ERR: select LED numbers 0-4 or ALL.");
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
  Serial.println("\nKrake manual LED test - issue #622");
  printHelp();
  printStatus();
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
  delay(1); // yield; does not affect the latched LED outputs
}
