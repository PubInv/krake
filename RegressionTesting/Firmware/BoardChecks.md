# Firmware Board Checks

Status: **draft**. Step-by-step checks that need a real Krake. They cover behaviour that a laptop test cannot reach, such as sound, buttons and a real Wi-Fi network. This is the start of the board checklist in [Backlog.md group 2](Backlog.md#2-tests-that-need-real-hardware--blocked-on-deciding-how-often-hil-runs-scopemd-6).

Each check lists what to set up, what to do, and what must happen. Write down the firmware version and the result (pass or fail, plus notes) every time a check is run.

## Bug checks

These make sure a fixed bug stays fixed. Run them on every release candidate, and after any change to the parts they cover.

### #605: Mute stops a long sound straight away

Bug: when a long sound file was playing, pressing Mute only took effect after the file finished. Expected: muting stops the sound at once.

The fix is on branch `605/mute-work-inst-long-mp3` (not merged yet). It stops playback from every place a mute can come from, so this check covers all of them.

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

The fix is on branch `606/firmware-reconnect-wifi-after-outage` (not merged yet). The laptop tests in [test_wifi_reconnect](../../Firmware/GPAD_API/test/native/test_wifi_reconnect/test_wifi_reconnect.cpp) check the retry steps against a fake Wi-Fi. This board check confirms it works with a real radio and router.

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
