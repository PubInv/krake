# Krake manual LED diagnostic

Standalone firmware for [issue #622](https://github.com/PubInv/krake/issues/622).
Use it to hold any combination of the five alarm LEDs steadily ON during
brightness and electrical measurements. The standard factory test is unchanged.

## Hardware

The command numbers follow the schematic net names, not the old LAMP1–LAMP5
numbering.

| Command ID | Schematic net | ESP32 GPIO |
| --- | --- | --- |
| 0 | Light0 | 12 |
| 1 | Light1 | 14 |
| 2 | Light2 | 27 |
| 3 | Light3 | 26 |
| 4 | Light4 | 25 |

References: [PWA_REV2 schematic](../../../../PWA_REV2/PWA_REV2.kicad_sch),
[production GPIO definitions](../../../GPAD_API/GPAD_API/GPAD_HAL.h), and
[DFPlayer BUSY definition](../../../GPAD_API/GPAD_API/DFPlayer.cpp).
On PWA_REV2, DFPlayer BUSY is GPIO4, not GPIO14. All five alarm LED outputs
are enabled. The mute/status LED on GPIO13 is outside this test and is not driven.

Verify the board revision, pin mapping and polarity before flashing; do not use
on hardware where GPIO14 is driven by another device. Remove external SPI
fixtures and verify supply/driver current limits before turning on all LEDs.
GPIO12 is a boot-strapping pin. All five LEDs are commanded LOW during setup;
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
| `LED 0 ON` | Turn Light0 ON |
| `LED 1 ON` | Turn Light1 ON |
| `LED 0 2 4 ON` | Turn three selected LEDs ON |
| `LED 2 OFF` | Turn Light2 OFF without changing the others |
| `LED ALL ON` | Turn all five alarm LEDs ON |
| `LED ALL OFF` | Turn all five alarm LEDs OFF |
| `LED STATUS` | Report all five commanded states |
| `HELP` | Print the command menu |

The LEDs retain their states until another command changes them or the device
resets. Status reports commanded GPIO levels, not measured optical output.
Invalid, incomplete or oversized commands leave outputs unchanged.

## Bench acceptance checklist (not yet executed)

- [ ] Verify board mapping, compile and flash.
- [ ] Confirm all five alarm LEDs are OFF after setup.
- [ ] Individually turn each LED ON and OFF, including Light1 (GPIO14).
- [ ] Send `LED 0 2 4 ON`; confirm three steady LEDs.
- [ ] Send `LED 2 OFF`; confirm Light0 and Light4 remain ON.
- [ ] Verify status and rejection of invalid commands (e.g. `LED 5 ON`).
- [ ] Confirm safe simultaneous current limits; send `LED ALL ON`.
- [ ] Confirm all five alarm LEDs remain steadily illuminated for measurement.
- [ ] Record board revision, LED selection, supply voltage, current and brightness.
- [ ] Send `LED ALL OFF`; confirm all five turn OFF.
- [ ] Reset and confirm all five return OFF after setup.

Reflash the normal factory-test or production firmware when finished.
