# Firmware Regression Testing

Regression testing docs for the Krake firmware ([../../Firmware](../../Firmware), primarily [GPAD_API](../../Firmware/GPAD_API)).

## Docs

- [Scope.md](Scope.md) — what's in/out of scope, one-time vs. repeated tests, relationship to the existing [factory test](../../Firmware/factoryTest), open questions to resolve as a team.
- [Backlog.md](Backlog.md) — what needs to get built, grouped by what's ready to start now vs. blocked on Scope.md's open questions.
- [BoardChecks.md](BoardChecks.md) — step-by-step checks that need a real Krake, starting with checks that fixed bugs #605 (mute delay) and #606 (Wi-Fi reconnect) stay fixed.

## Status

Scope drafted and grounded in the current codebase (see Scope.md — most structural questions resolved by reading the code; a handful of process/infra decisions remain open in §6, out for review in the PR). Task list drafted on top of it. No test cases written yet — that's next, after the blocking decisions land.

## Back to hub

[← Regression Testing home](../README.md)
