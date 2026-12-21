# Getting Started with the Krake Firmware

A step-by-step guide for people new to the Krake firmware. It takes you from a fresh computer to a Krake running firmware you built yourself.

The Krake firmware is built with **PlatformIO**, a free tool that installs the ESP32 compiler and every library the firmware needs. You do not need to install libraries by hand. Arduino IDE is no longer supported for current firmware; see [Arduino IDE](#arduino-ide-older-releases-only) at the end if you must use it.

For more detail on any step, see [README.md](README.md).

## What you need

- A computer running Windows, macOS or Linux.
- A Krake, and a USB cable that carries data (some cables only charge).
- About 1 GB of free disk space and an internet connection for the first build.

## 1. Install the tools

1. Install [Visual Studio Code](https://code.visualstudio.com/) (VS Code), a free code editor.
2. Open VS Code. Click the **Extensions** icon on the left (four small squares).
3. Search for **PlatformIO IDE** and click **Install**. Wait until it says the install is finished, then restart VS Code.

## 2. Get the code

If you use Git:

```
git clone https://github.com/PubInv/krake.git
```

Or, on the [Krake GitHub page](https://github.com/PubInv/krake), click **Code > Download ZIP** and unzip it.

## 3. Open the firmware project

The firmware project is the `Firmware/GPAD_API` folder, **not** the top of the repository. PlatformIO only finds the project when you open the folder that holds `platformio.ini`.

1. In VS Code, click the PlatformIO icon (an ant head) on the left.
2. Click **Pick a folder** (or **PIO Home > Projects & Configuration > Add Existing**).
3. Choose `krake/Firmware/GPAD_API`.

The first time, PlatformIO downloads the ESP32 tools and libraries. This can take several minutes.

## 4. Build the firmware

In the PlatformIO panel, open **esp32dev > General** and click **Build**. When it finishes you should see `SUCCESS`.

From a terminal in `Firmware/GPAD_API` you can do the same with:

```
pio run
```

## 5. Put the firmware on the Krake

1. Connect the Krake to your computer with the USB cable.
2. In the PlatformIO panel, click **esp32dev > General > Upload**.
3. If the upload cannot connect, put the Krake in boot mode and try again:
   hold **BOOT**, press and release **RESET**, then release **BOOT**.

The Krake also stores web pages and settings files in its flash memory (the `data` folder). Upload them once, and again whenever the `data` folder changes: **esp32dev > Platform > Upload Filesystem Image**.

## 6. Talk to the Krake

1. Click **esp32dev > General > Monitor**. This opens the serial monitor at 115200 baud.
2. Type a command and press Enter. Commands are lowercase:

| Type | What happens |
| --- | --- |
| `h` | Shows the list of commands |
| `a2Hello` | Raises a level 2 alarm with the message "Hello" (levels 0 to 5, `a0` clears) |
| `s` | Mutes the alarm sound |
| `u` | Unmutes |
| `i` | Shows system information |

After each command the Krake prints its state, for example `Muted: NO` and `LVL: 2`.

## 7. Run the laptop tests

Some firmware logic has tests that run on your computer, with no Krake needed. From a terminal in `Firmware/GPAD_API`:

```
pio test -e native
```

Each test prints `PASSED` or `FAILED`. These tests also run automatically on GitHub for firmware pull requests, once that check is merged.

The laptop tests need a C++ compiler on your computer. On Windows, install one with [MSYS2](https://www.msys2.org/) (MinGW g++); on macOS, run `xcode-select --install`; on Linux, install `g++`.

## Common problems

| Problem | What to try |
| --- | --- |
| PlatformIO says it cannot find a project | You opened the wrong folder. Open `Firmware/GPAD_API`. |
| Upload says no serial port, or the port is busy | Close any other serial monitor. Try another USB cable. Install the USB-to-serial driver for your board (often CP210x or CH340). |
| Upload starts but fails to connect | Put the Krake in boot mode (step 5) and upload again. |
| The web pages on the Krake are missing | Run **Upload Filesystem Image** (step 5). |
| Typing `S` or `H` does nothing | Commands are lowercase: `s`, `u`, `h`. |

## Arduino IDE (older releases only)

Current firmware does not build in Arduino IDE. Since release **0.50**, the firmware uses the GPAP message library in `Firmware/GPAD_API/lib/GPAP`, and Arduino IDE does not look in that folder.

The last release that builds in Arduino IDE without moving project files is **[0.47](https://github.com/PubInv/krake/releases/tag/0.47)** (January 2026). To build it:

1. Download release 0.47 and open `Firmware/GPAD_API/GPAD_API/GPAD_API.ino` in Arduino IDE.
2. Install ESP32 board support (Espressif Systems) and choose the board **ESP32 Dev Module**.
3. Install these libraries from the Library Manager: RotaryEncoder (mathertel), PubSubClient (knolleary), ArduinoMenu library (neu-rah), DailyStruggleButton (cygig), streamFlow (neu-rah), DFRobotDFPlayerMini (DFRobot), WiFiManager (tzapu), ElegantOTA (ayushsharma82), LiquidCrystal_I2C (marcoschwartz), and ESPAsyncWebServer with its AsyncTCP dependency.
4. ElegantOTA must be switched to "async" mode. PlatformIO does this with a build flag; in Arduino IDE, open `ElegantOTA.h` in your Arduino libraries folder and set `ELEGANTOTA_USE_ASYNC_WEBSERVER` to `1`.

This was worked out by reading the code at each release. It has not been checked by building 0.47 in Arduino IDE, so please report any step that does not work.
