# Firmware Board Checks

Status: **ready for the first run**. Step-by-step checks that need a real Krake. They cover what a laptop test cannot reach: lights, sound, screen, buttons, a real Wi-Fi network and a real MQTT broker. This is the board checklist from [Backlog.md group 2](Backlog.md#2-tests-that-need-real-hardware--blocked-on-deciding-how-often-hil-runs-scopemd-6).

## How to use this checklist

- **When:** run every check on each release candidate (see [Scope.md §6](Scope.md#6-open-questions-for-the-team)). After a smaller change, run the checks for the parts it touches.
- **Record:** write the firmware version, date, and pass or fail for each check in the [run log](#run-log) at the end. Add a note for every fail.
- **Current vs. proposed:** each check describes how the firmware works **today**. Where the team has talked about changing that, the check says **Proposed** and the open question is in [Questions.md](Questions.md). A check is never failed for matching today's behaviour.

**You need**
- A Krake with its SD card (sound files) and the filesystem image uploaded.
- A computer with a serial monitor at 115200 baud, and Python 3 with `pyserial` for the [serial check script](tools/serial_check.py).
- A Wi-Fi network you can switch off (a phone hotspot is fine).
- An MQTT tool that can send and watch messages, for example `mosquitto_pub` and `mosquitto_sub`, pointed at the same broker as the Krake. The Krake listens for alarms on a topic ending in `_ALM` and replies on a topic ending in `_ACK`. Both full names are on its settings page.
- For the SPI checks only: a second board that can send and receive on the SPI port (see [Questions.md](Questions.md), item 8).

## Release checklist

| # | Check | Section |
| --- | --- | --- |
| 1 | Start-up and self-check | [1](#1-start-up-and-self-check) |
| 2 | Serial commands (script) | [2](#2-serial-commands) |
| 3 | Alarm levels: lights, screen, sound | [3](#3-alarm-levels-lights-screen-and-sound) |
| 4 | Mute and unmute | [4](#4-mute-and-unmute) |
| 5 | Knob menu actions send the right reply | [5](#5-knob-menu-actions-send-the-right-reply) |
| 6 | Settings stay inside limits and survive a restart | [6](#6-settings-stay-inside-limits-and-survive-a-restart) |
| 7 | Alarms over MQTT | [7](#7-alarms-over-mqtt) |
| 8 | Alarms keep working when the network is down | [8](#8-alarms-keep-working-when-the-network-is-down) |
| 9 | Works with a single input path | [9](#9-works-with-a-single-input-path) |
| 10 | Wi-Fi setup hotspot | [10](#10-wi-fi-setup-hotspot) |
| 11 | SPI copy of outgoing messages | [11](#11-spi-copy-of-outgoing-messages) |
| 12 | Restart and firmware update | [12](#12-restart-and-firmware-update) |
| 13 | Bug check #605 | [#605](#605-mute-stops-a-long-sound-straight-away) |
| 14 | Bug check #606 | [#606](#606-krake-joins-wi-fi-again-after-an-outage) |

### 1. Start-up and self-check

**Steps**
1. Connect the serial monitor, then power the Krake on.
2. When start-up has finished, send `i`.

**Must happen**
- The screen shows the start-up screen, then the main screen. No light stays on.
- The `i` reply starts with `=== KRAKE SYSTEM INFO ===`, shows the firmware version (`FW:`), and shows `Setup errors: none`.
- Start-up finishes in under 30 seconds, also when Wi-Fi is not set up.

### 2. Serial commands

Run the script with the Krake connected over USB:

```
python tools/serial_check.py --port COM5 --pause
```

It sends 15 commands (help, alarm levels, mute, unmute, bad input, system info) and checks each reply. With `--pause` it stops at each step where you need to look at the lights, screen or sound, and tells you what to look for.

**Must happen**
- The script ends with `15 of 15 checks passed`.
- Every "WATCH" step looks as described.

Today's behaviour worth knowing: commands are lowercase. `S`, `U` and `H` are refused with `bad format of command!`, while `I` and `R` are accepted. See [Questions.md](Questions.md), item 2.

### 3. Alarm levels: lights, screen and sound

**Steps.** Send each command over serial and look at the Krake.

| Send | Lights on | Screen | Sound |
| --- | --- | --- | --- |
| `a0` | none | no alarm | none |
| `a1Level one` | 1 | "Level one" | the level 1 sound |
| `a2Level two` | 2 | "Level two" | the level 2 sound |
| `a3Level three` | 3 | "Level three" | the level 3 sound |
| `a4Level four` | 4 | "Level four" | the level 4 sound |
| `a5Level five` | all 5 | "Level five" | the level 5 sound |

**Must happen**
- Lights, screen and sound match the table. Level N lights the first N lights.
- A new alarm replaces the old one straight away (level, message and sound).
- The alarm sound repeats at the alarm repeat time set in the menu.

### 4. Mute and unmute

**Steps and must happen**
1. Set the mute time to 1 minute in the menu. Send `a3Mute test`.
2. Press the **Mute button**. The sound stops within 1 second; lights and screen still show the alarm. After 1 minute the sound comes back on its own.
3. Send `s`. The sound stops. Wait 2 minutes: it stays muted. (Today `s` mutes until unmuted, whatever the mute time is set to.)
4. Send `u`. The sound comes back.
5. Set the mute time to 0 (mute until unmuted). Press the Mute button. Wait 2 minutes: it stays muted. Press the Mute button again or send `u`: the sound comes back.
6. While muted, send `a5More serious`. **Today:** the Krake stays muted and shows the new alarm. **Proposed:** some alarms may be allowed to break through mute. See [Questions.md](Questions.md), item 1.

### 5. Knob menu actions send the right reply

**Setup.** Krake connected to MQTT. Watch its reply topic (`..._ACK`) with your MQTT tool.

**Steps.** For each action: send `a2Door open[DOR]{T42}` over serial, then on the alarm screen turn the knob to the action and press it.

| Action | Reply on the `_ACK` topic |
| --- | --- |
| Acknowledge | `oa{T42}` |
| Dismiss | `od{T42}` |
| Shelve | `os{T42}` |
| Complete | `oc{T42}` |

**Must happen**
- Each action sends exactly one reply, matching the table, within 2 seconds.
- The screen confirms the action.

### 6. Settings stay inside limits and survive a restart

**Steps**
1. In the menu, try to turn each setting past its limits: volume below 1 and above 100, mute time above 60 minutes, alarm repeat below 1 and above 300 seconds.
2. Set volume to 40, mute time to 7 minutes and alarm repeat to 20 seconds.
3. Power the Krake off and on.

**Must happen**
- The menu stops at the limits: volume 1 to 100, mute time 0 to 60, alarm repeat 1 to 300.
- After the restart, the settings are still 40, 7 and 20.
- COM port and MQTT settings that were set before the restart are also kept.

The same limits are checked on a laptop by `test_operator_settings`.

### 7. Alarms over MQTT

**Steps**
1. Publish `a3Over MQTT{M1}` to the Krake's `_ALM` topic.
2. Acknowledge it from the knob menu.

**Must happen**
- Within 2 seconds the Krake shows level 3, "Over MQTT", and the sound plays.
- The reply `oa{M1}` arrives on the `_ACK` topic.
- Serial output shows the same alarm state as when the alarm is sent over serial.

### 8. Alarms keep working when the network is down

**Steps**
1. With Wi-Fi and MQTT connected, stop the MQTT broker (or block it).
2. Send `a4Broker down` over serial. Then mute and unmute.
3. Switch the Wi-Fi network off. Repeat step 2 with `a4Wi-Fi down`.
4. Bring the broker and Wi-Fi back.

**Must happen**
- In steps 2 and 3, alarms sound, show and light up as normal, and mute/unmute works. No delay of more than 1 second.
- After step 4, MQTT reconnects by itself (also see bug check #606), and messages queued while it was down are sent.

### 9. Works with a single input path

Three short runs. In each, raise an alarm through the one input, check lights, screen and sound, then mute and unmute.

| Run | Setup | Send the alarm by |
| --- | --- | --- |
| COM only | Wi-Fi not set up (credentials cleared), SPI not connected | serial (`a3COM only`) |
| SPI only | Wi-Fi not set up, serial monitor closed | the SPI sender board |
| No Wi-Fi | Wi-Fi credentials cleared, everything else normal | serial and SPI |

**Must happen**
- In each run the Krake starts within 30 seconds and does not wait for Wi-Fi.
- The alarm sounds, shows and lights up; mute and unmute work.

### 10. Wi-Fi setup hotspot

**Steps**
1. Clear the saved Wi-Fi details (LCD **Developer Mode** menu, or the settings page). The Krake restarts.
2. On a phone, join the Krake's setup hotspot. The setup page opens (or go to `192.168.4.1`).
3. Enter your Wi-Fi details and save.

**Must happen**
- After step 1, the Krake starts its setup hotspot.
- After step 3, it joins your network, shows its new IP address, and connects to MQTT.
- After a power cycle it joins the same network without asking again.

### 11. SPI copy of outgoing messages

**Setup.** The SPI sender/receiver board connected to the Krake's SPI port.

**Steps**
1. With MQTT connected, trigger a reply (for example acknowledge an alarm, as in check 5).
2. Stop MQTT and trigger another reply.

**Must happen**
- Both times, the SPI board receives a frame starting with `KRK1`, holding the same topic and message that went (or would have gone) to MQTT. See the frame layout in [the firmware README](../../Firmware/GPAD_API/README.md).

### 12. Restart and firmware update

**Steps**
1. Send `r` over serial.
2. Upload a new build through the update page on the Krake (ElegantOTA). Use a build with a different version number.

**Must happen**
- After `r`, the Krake prints `Software reset requested.`, restarts, and keeps its settings.
- After the update, the Krake restarts by itself and `i` shows the new version (`FW:`). Settings are kept.

## Bug checks

These make sure a fixed bug stays fixed. Run them on every release candidate, and after any change to the parts they cover.

### #605: Mute stops a long sound straight away

Bug: when a long sound file was playing, pressing Mute only took effect after the file finished. Expected: muting stops the sound at once.

The fix is on branch `605/mute-work-inst-long-mp3` (not merged yet; more work is planned on it). It stops playback from every place a mute can come from, so this check covers all of them.

**Why a board check and not a laptop test:** the mute code sits in the screen, button and sound files (`GPAD_HAL.cpp`, `GPAD_menu.cpp`, `GPAD_API.ino`), which need the real hardware. A laptop test would mean moving firmware code around first, which this test work does not do.

**Setup**
- Krake with an SD card that has a long sound file (about 13 seconds) as file 2, for example `sweep_full_-6dBFS.mp3`.
- Mute duration set to a few minutes in the menu.
- A serial monitor connected at 115200 baud.

**Steps.** For each mute method below: send `a1` so the long file starts, wait about 3 seconds so it is clearly playing, then mute.

| # | Mute method | What to do |
|---|---|---|
| 1 | Mute button | Press the Mute button |
| 2 | Serial command | Send `s` |
| 3 | LCD menu, timed mute | Use the menu's mute-for-the-set-time option |
| 4 | LCD menu, mute forever | Use the menu's mute-forever option |
| 5 | Alarm screen, knob | On the alarm screen, turn the knob to the mute option and press it |
| 6 | Web page | Turn mute on from the settings page (`/settings/mute`) |

**Must happen, for every method**
- The sound stops within 1 second of the mute. It does not play to the end of the file.
- The sound does not start again while the Krake is muted.
- The screen and lights still show the alarm.
- After unmute (`u`, button, or menu), the alarm sound plays again.

### #606: Krake joins Wi-Fi again after an outage

Bug: when the Wi-Fi network went down for about 2 minutes, the Krake switched to its setup hotspot and never joined the network again, even after the network came back. Expected: it joins the network again by itself.

The fix is on branch `606/firmware-reconnect-wifi-after-outage` (not merged yet; more work is planned on it). The laptop tests in [test_wifi_reconnect](../../Firmware/GPAD_API/test/native/test_wifi_reconnect/test_wifi_reconnect.cpp) check the retry steps against a fake Wi-Fi. This board check confirms it works with a real radio and router.

**Setup**
- Krake connected to a Wi-Fi network you control (a phone hotspot is fine) and to MQTT.
- A serial monitor connected at 115200 baud.
- Note the Krake's IP address from the screen or the serial output.

**Steps**
1. Confirm the Krake is connected: it shows its IP address, and an alarm sent over MQTT is shown.
2. Turn the Wi-Fi network off for 2 minutes.
3. Watch the Krake. It may start its setup hotspot. That is allowed.
4. Turn the Wi-Fi network back on.
5. Wait up to 2 minutes.
6. Repeat steps 2 to 5 with an outage of about 10 minutes.

**Must happen**
- Within 2 minutes of the network coming back, the Krake is on the network again. It shows an IP address on the network (not the hotspot address `192.168.4.1`).
- MQTT reconnects, and a new alarm sent over MQTT is shown and sounds.
- No one has to touch the Krake, restart it, or enter the Wi-Fi details again.
- While the network was down, alarms sent over the COM (serial) port still worked.

## Run log

Copy this table for each run.

| Date | Firmware (`FW:`) | Board / setup | Checks run | Result | Notes |
| --- | --- | --- | --- | --- | --- |
| | | | 1–14 | | |
