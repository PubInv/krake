# Firmware Regression Testing

Regression testing docs for the Krake firmware ([../../Firmware](../../Firmware), primarily [GPAD_API](../../Firmware/GPAD_API)).

## Docs

- [Scope.md](Scope.md) — what's in/out of scope, one-time vs. repeated tests, relationship to the existing [factory test](../../Firmware/factoryTest), open questions to resolve as a team.
- [Backlog.md](Backlog.md) — what needs to get built, grouped by what's ready to start now vs. blocked on Scope.md's open questions.
- [BoardChecks.md](BoardChecks.md) — the board checklist: step-by-step checks that need a real Krake, run on each release candidate. Includes the checks for bugs #605 (mute delay) and #606 (Wi-Fi reconnect), and a run log.
- [Questions.md](Questions.md) — open questions found while writing tests, each with what the firmware does today.
- [tools/serial_check.py](tools/serial_check.py) — script that sends serial commands to a Krake and checks the replies (board check 2).

## Status

| Part | State | Where |
| --- | --- | --- |
| Scope and task list | Written, approved in review | [Scope.md](Scope.md), [Backlog.md](Backlog.md) |
| Automatic check on every firmware PR (laptop tests + ESP32 build) | In review | PR #620 |
| Laptop tests: GPAP messages | 20 tests | PR #620 |
| Laptop tests: alarm state, mute timer, Wi-Fi retry (#606) | 29 tests (3 switched off until the #606 fix is merged) | PR #621 |
| Laptop tests: settings limits, serial input, MQTT send queue | 47 tests | PR #630 |
| Board checklist and serial check script | Written, not yet run on a board | [BoardChecks.md](BoardChecks.md) |
| First full run on a real Krake | Waiting for a board | — |

Total laptop tests: 96 (93 pass, 3 switched off for #606). No firmware code was changed to add them.

Next: run the board checklist on a real Krake, and answer [Questions.md](Questions.md). After that, refactoring can start, with these tests showing that nothing changed by accident.

## Back to hub

[← Regression Testing home](../README.md)
