# Krake manual LED diagnostic

**Firmware version:** `v0.1.0` (2026-12-06)

Standalone firmware for [issue #622](https://github.com/PubInv/krake/issues/622).
Use it to hold any combination of the six LEDs steadily ON during
brightness and electrical measurements. The standard factory test is unchanged.

## Hardware

The command IDs are zero-based. LED0–LED4 are externally visible alarm LEDs;
LED5 is internal and cannot be seen.

| Command ID | LED name | ESP32 GPIO |
| --- | --- | --- |
| 0 | LED0 | 12 |
| 1 | LED1 | 14 |
| 2 | LED2 | 27 |
| 3 | LED3 | 26 |
| 4 | LED4 | 25 |
| 5 | LED5 (internal, not visible) | 13 |

References: [PWA_REV2 schematic](../../../../PWA_REV2/PWA_REV2.kicad_sch),
[production GPIO definitions](../../../GPAD_API/GPAD_API/GPAD_HAL.h), and
[DFPlayer BUSY definition](../../../GPAD_API/GPAD_API/DFPlayer.cpp).
On PWA_REV2, DFPlayer BUSY is GPIO4, not GPIO14. All six LED outputs are enabled, including the internal LED on GPIO13.

Verify the board revision, pin mapping and polarity before flashing; do not use
on hardware where GPIO14 is driven by another device. Remove external SPI
fixtures and verify supply/driver current limits before turning on all LEDs.
GPIO12 is a boot-strapping pin. All six LEDs are commanded LOW during setup;
hardware determines pin states before setup. No Wi-Fi, LCD, SPI or audio
initialization is performed.

## Build and run

From the repository root:

```sh
cd Firmware/factoryTest/component-Focused/LED
pio run
pio run -t upload
pio device monitor
```

Use a 115200 baud serial terminal with LF or CRLF endings. Commands are
case-insensitive. Alternatively, open `LED_Manual_Test/LED_Manual_Test.ino` in
Arduino IDE and select the appropriate ESP32 board.

## Commands

| Command | Behavior |
| --- | --- |
| `LED 0 ON` | Turn LED0 ON |
| `LED 1 ON` | Turn LED1 ON |
| `LED 0 2 4 ON` | Turn three selected LEDs ON |
| `LED 2 OFF` | Turn LED2 OFF without changing the others |
| `LED 0 1 2 3 4 ON` | Turn all five external LEDs ON (internal LED unchanged) |
| `LED 5 ON` | Turn the internal LED ON |
| `LED 5 OFF` | Turn the internal LED OFF |
| `LED ALL ON` | Turn all six LEDs ON |
| `LED ALL OFF` | Turn all six LEDs OFF |
| `LED STATUS` | Report all six commanded states |
| `VERSION` | Report firmware version |
| `HELP` | Print the command menu |

The LEDs retain their states until another command changes them or the device
resets. Status reports commanded GPIO levels, not measured optical output.
Invalid, incomplete or oversized commands leave outputs unchanged.

## Bench acceptance checklist (not yet executed)

- [ ] Verify board mapping, compile and flash.
- [ ] Confirm all six commanded states are OFF after setup.
- [ ] Individually turn each LED ON and OFF, including LED1 (GPIO14). Verify LED5 (GPIO13) electrically; it is not externally visible.
- [ ] Send `LED 0 2 4 ON`; confirm three steady LEDs.
- [ ] Send `LED 2 OFF`; confirm LED0 and LED4 remain ON.
- [ ] Verify status and rejection of invalid commands (e.g. `LED 6 ON`).
- [ ] Confirm safe simultaneous current limits; send `LED ALL ON`.
- [ ] Confirm all five external LEDs remain steadily illuminated for measurement; verify the internal LED electrically.
- [ ] Record board revision, LED selection, supply voltage, current and brightness.
- [ ] Send `LED ALL OFF`; confirm all six commanded states are OFF.
- [ ] Reset and confirm all six return OFF after setup.

Reflash the normal factory-test or production firmware when finished.

## Revision history

| Version | Date | Changes |
| --- | --- | --- |
| v0.1.0 | 2026-12-06 | First versioned diagnostic; consistent LED terminology, all six GPIOs, internal LED identification and version reporting. |
