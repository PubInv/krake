# Krake manual LED diagnostic

Standalone firmware for [issue #622](https://github.com/PubInv/krake/issues/622).
It holds selected LEDs at a stable commanded level for brightness and electrical
measurements. It does not modify or replace the standard factory test.

## Hardware and safety

Pin mapping and active-HIGH polarity follow the existing FactoryTest_wMenu sketch.

| Command ID | Output | GPIO | Notes |
| --- | --- | --- | --- |
| 1 | LAMP1 | 12 | ESP32 boot-strapping pin |
| 2 | LAMP2 | 14 | Protected by default: may share DFPlayer BUSY |
| 3 | LAMP3 | 27 | Shared with SPI CS |
| 4 | LAMP4 | 26 | Shared with SPI SCK |
| 5 | LAMP5 | 25 | Shared with SPI MISO |
| 6 | LED_Status | 13 | Mute/status LED |

Disconnect external SPI/loopback fixtures before running this test. Verify the
board revision and LED polarity against the schematic before flashing. Confirm
supply and LED-driver current limits before simultaneous illumination.
GPIO14 is configured as an input with no pull-up by default; commands targeting
it are rejected without changing any outputs. ALL applies only to controllable
outputs. Enable LAMP2 by changing KRAKE_ENABLE_LAMP2 to 1 in platformio.ini
only after verifying no other device drives GPIO14 on the specific hardware
(or physically isolating the conflicting output). Never enable it merely
because audio firmware is not running.

All controllable LEDs are set LOW in setup; behavior before setup (including
reset/boot strapping) is determined by hardware. No Wi-Fi, LCD, audio or SPI
initialization is performed.

## Build and run

From this directory, with PlatformIO installed:

```sh
pio run
pio run -t upload
pio device monitor
```

Use a 115200 baud serial terminal with LF or CRLF line endings. Commands are
case-insensitive. Alternatively open LED_Manual_Test/LED_Manual_Test.ino in
Arduino IDE, choose the appropriate ESP32 board, and open Serial Monitor.

| Command | Behavior |
| --- | --- |
| LED 1 ON | Turn LAMP1 on |
| LED 1 3 5 ON | Turn selected lamps on, leave other states unchanged |
| LED 3 OFF | Turn only LAMP3 off |
| LED 6 ON | Turn mute/status LED on |
| LED ALL ON | Turn every controllable output on |
| LED ALL OFF | Turn every controllable output off |
| LED STATUS | Report commanded output states |
| HELP | Print command menu |

States persist until a command changes them or the ESP32 resets. Status is
commanded GPIO state, not a measurement of actual optical output. Invalid,
incomplete, oversized or protected commands do not change any output.

## Bench acceptance checklist (not yet executed)

- [ ] Build and flash the standalone firmware on the intended PCB revision.
- [ ] Confirm all controllable LEDs are off at startup.
- [ ] Send LED 1 ON; confirm steady illumination for the full measurement.
- [ ] Send LED 3 5 ON; confirm LAMP1 remains on.
- [ ] Send LED 3 OFF; confirm LAMP1 and LAMP5 remain on.
- [ ] Send LED 2 ON and LED 1 2 OFF; confirm rejection and unchanged states.
- [ ] Send malformed and oversized commands; confirm unchanged states.
- [ ] Verify LED ALL ON only after verifying safe simultaneous current load.
- [ ] Send LED ALL OFF; confirm controllable LEDs turn off.
- [ ] Reset; confirm controllable LEDs return off after setup.
- [ ] Record board revision, supply voltage, LED combination, current and brightness.

Reflash the normal factory-test or production firmware when finished.
