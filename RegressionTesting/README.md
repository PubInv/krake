# Krake Regression Testing

Master reference hub for Krake regression testing documentation. Start here, then click through to the subsystem you need.

This is a living set of docs, built incrementally, small pieces at a time — scope decided before any test itself is written, updated as decisions get made rather than left to go stale.

## Sections

| Subsystem | Status | Docs |
| --- | --- | --- |
| Firmware | Laptop tests and board checklist written; first board run pending | [Firmware/README.md](Firmware/README.md) |
| Hardware | Not started | — |

More sections get added here as we pick up each subsystem. Nothing beyond Firmware is in scope yet.

## How this hub works

- This file is the master doc — it only ever holds a short index and links out.
- Each subsystem gets its own folder with a local `README.md` acting as that subsystem's index, plus supporting docs (scope, test plan, test cases, results) added as they're written.
- Detail belongs in the subsystem docs, not here — keep this page short so it stays useful as a jumping-off point.

## Current focus

Firmware regression testing, complete firmware coverage. See [Firmware/README.md](Firmware/README.md) for what is done and what is next. The laptop tests and the board checklist are written; the next step is the first full run on a real Krake.
