# Firmware Regression Testing — Open Questions

Status: **open**. Questions found while writing the tests and the board checklist. Each one says what the firmware does **today**, so tests and checks can follow today's behaviour until the team decides. When a question is answered, write the answer here, update the matching test or check, and move it to [Answered](#answered).

## Behaviour

**1. Can a serious alarm break through mute?**
- Today: when the Krake is muted, a new alarm (even level 5) is shown and lit, but stays silent until unmuted or the mute time ends.
- Proposed (discussed 6 Dec): when an alarm is defined, an option could let it override mute. Not coded.
- To decide: which alarms can override mute, where that option lives (in the GPAP message, or in Krake settings), and what happens to the mute timer afterwards.
- Affects: [BoardChecks.md](BoardChecks.md) check 4, step 6; laptop test `test_alarm_does_not_change_mute_state`.

**2. Should uppercase commands be accepted?**
- Today: `s`, `u`, `h` must be lowercase; `S`, `U`, `H` are refused with an error. But `I` and `R` are accepted as well as `i` and `r`, so the rule is mixed.
- Agreed so far: tests and README use lowercase. Accepting uppercase is a separate decision.
- To decide: accept uppercase for all commands, for none, or leave as is.

**3. `s` mutes until unmuted, but the Mute button uses the mute time. Intended?**
- Today: the serial command `s` always mutes until `u`. The Mute button and menu use the mute time from settings (0 to 60 minutes).
- To decide: should `s` also follow the mute time?

**4. Long alarm IDs lose their closing brace in replies.**
- Today: knob-menu replies are built in a 32-byte space. An alarm ID longer than about 27 characters is cut, so the reply loses its closing `}` (for example `oa{999...9` instead of `oa{999...9}`). Nothing crashes. Laptop test: `test_gpap_response_with_very_long_id_does_not_overflow`.
- To decide: what is the longest alarm ID GPAP allows? Then either make the space bigger or refuse longer IDs.

**5. Which sound goes with each alarm level?**
- Today: the board checklist says "the level N sound" without naming files.
- To decide: the expected sound file for each level, and whether level 1 should make a sound at all. Then check 3 can name them.

## Known bugs that tests are waiting on

**6. #605 (mute delay) and #606 (Wi-Fi reconnect) fixes.**
- Today: both fixes are on branches without a PR, and more work is planned on them (19 Dec).
- Ready: three #606 laptop tests are written and switched off (`FIX_606_MERGED`); board checks for both bugs are in [BoardChecks.md](BoardChecks.md).
- Next: once each fix is merged, switch on the #606 tests and run both board checks.

**7. #615 (two serial ports share one line buffer) and #616 (MQTT queue shared with the web page task).**
- Today: laptop tests cover one serial port and one task only, so they do not show these bugs.
- To decide: who fixes them and when. A test for each can be added with the fix.

## Test setup

**8. What sends alarms over SPI for the board checks?**
- Board checks 9 and 11 need a second board that sends alarms to the Krake over SPI and reads the `KRK1` frames it sends back.
- To decide: is there a reference SPI sender (board and sketch) we should use?

**9. Testing command handling and incoming MQTT on a laptop.**
- Today: what each command does is decided in `interpretBuffer()` inside `GPAD_HAL.cpp`, and the MQTT settings helpers (`extractJsonString`, `parseCsvIntoTopics`, topic checks) are inside `GPAD_API.ino`. Both files need the real hardware libraries, so they cannot be built on a laptop.
- Proposal: as the first refactoring step in January, move these into their own small files without changing what they do. The laptop tests can then cover them, and the current tests will show nothing else changed.

**10. Anything explicitly out of scope?**
- Still open from [Scope.md §6](Scope.md#6-open-questions-for-the-team): are there GPAD_API modules or behaviours we should leave out of regression testing?

## Answered

| Question | Answer | Date |
| --- | --- | --- |
| Uppercase or lowercase `s`, `u`, `h` in README and tests? | Lowercase. README updated. | 6 Dec 2026 |
| PlatformIO or Arduino IDE as the main build tool? | PlatformIO. Beginner guide names the last Arduino IDE release (0.47). | 1 Dec 2026 |
