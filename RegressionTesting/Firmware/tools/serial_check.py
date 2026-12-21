#!/usr/bin/env python3
"""Serial check for a Krake on the bench.

Sends a fixed list of serial commands to a Krake and checks each reply.
It covers the serial part of the board checklist (BoardChecks.md, section
"Serial commands"). The person running it still watches the lights, screen
and sound; the script prints what to look for at each step.

The script never sends the restart command (r) and never changes saved
settings. It finishes by clearing the alarm (a0) and unmuting (u).

Needs Python 3.8+ and pyserial:
    pip install pyserial

Usage:
    python serial_check.py --port COM5            (Windows)
    python serial_check.py --port /dev/ttyUSB0    (Linux / macOS)
    python serial_check.py --list                 (show serial ports)

Exit code 0 means every check passed, 1 means at least one failed.
"""

import argparse
import json
import sys
import time

try:
    import serial
    import serial.tools.list_ports
except ImportError:  # pragma: no cover - message for the person running it
    serial = None

BAUD = 115200
LONGEST_LINE = 130  # gpad_serial.cpp: COMMAND_BUFFER_SIZE - 1


class Check:
    """One command, the text the reply must contain, and what to watch."""

    def __init__(self, name, command, expect, watch="", forbid=(), json_reply=False):
        self.name = name
        self.command = command
        self.expect = list(expect)
        self.watch = watch
        self.forbid = list(forbid)
        self.json_reply = json_reply


CHECKS = [
    Check("Help", "h", ["PubInv GPAD commands"]),
    Check("Clear alarm", "a0", ["LVL: 0", "No Message."],
          watch="All five lights off. No alarm sound."),
    Check("Level 1 alarm", "a1Level one", ["LVL: 1", "Msg: Level one"],
          watch="1 light on. Message shown on the screen."),
    Check("Level 3 alarm", "a3Pump stopped", ["LVL: 3", "Msg: Pump stopped"],
          watch="3 lights on. Alarm sound plays."),
    Check("Level 5 alarm", "a5Fire", ["LVL: 5", "Msg: Fire"],
          watch="All 5 lights on. Alarm sound plays."),
    Check("Alarm with type and id", "a2Door open[DOR]{T42}", ["LVL: 2", "Msg: Door open"],
          watch="2 lights on. Screen shows the new message (it replaced the level 5 alarm)."),
    Check("Mute", "s", ["Muted: YES"],
          watch="Sound stops within 1 second. Lights and screen still show the alarm."),
    Check("Unmute", "u", ["Muted: NO"],
          watch="Alarm sound plays again."),
    Check("Level out of range is refused", "a6Too high", ["GPAP alarm parse failed.", "bad format of command!", "LVL: 2"],
          watch="Nothing changes: still the level 2 alarm."),
    Check("Unknown command is refused", "z", ["bad format of command!", "LVL: 2"]),
    Check("Too-long line is refused", "a1" + "x" * (LONGEST_LINE - 1), ["bad format of command!"],
          forbid=["Msg: x"]),
    Check("System info", "i", ["=== KRAKE SYSTEM INFO ===", "FW: "]),
    Check("System info as JSON", "j", [], json_reply=True),
    Check("Finish: clear alarm", "a0", ["LVL: 0"]),
    Check("Finish: unmute", "u", ["Muted: NO"]),
]


def read_reply(port, seconds):
    """Read everything the Krake prints for a few seconds."""
    end = time.time() + seconds
    chunks = []
    while time.time() < end:
        waiting = port.in_waiting
        if waiting:
            chunks.append(port.read(waiting))
            end = max(end, time.time() + 0.3)  # keep reading while text flows
        else:
            time.sleep(0.05)
    return b"".join(chunks).decode("utf-8", errors="replace")


def find_json(text):
    """Return the first complete JSON object in text, or None."""
    start = text.find("{")
    while start != -1:
        depth = 0
        for i in range(start, len(text)):
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    try:
                        return json.loads(text[start:i + 1])
                    except ValueError:
                        break
        start = text.find("{", start + 1)
    return None


def run_check(port, check, wait, pause):
    port.reset_input_buffer()
    port.write((check.command + "\n").encode("ascii"))
    reply = read_reply(port, wait)

    problems = [f'missing "{text}"' for text in check.expect if text not in reply]
    problems += [f'unexpected "{text}"' for text in check.forbid if text in reply]
    if check.json_reply and find_json(reply) is None:
        problems.append("no valid JSON in reply")

    shown = check.command if len(check.command) <= 30 else check.command[:27] + "..."
    status = "PASS" if not problems else "FAIL"
    print(f"[{status}] {check.name:32} sent: {shown}")
    for problem in problems:
        print(f"         {problem}")
    if problems:
        print("         reply was:")
        for line in reply.strip().splitlines()[-12:]:
            print(f"           | {line}")
    if check.watch:
        print(f"         WATCH: {check.watch}")
        if pause:
            input("         Press Enter when checked... ")
    return not problems, reply


def main():
    parser = argparse.ArgumentParser(description="Check a Krake's serial commands.")
    parser.add_argument("--port", help="serial port, for example COM5 or /dev/ttyUSB0")
    parser.add_argument("--list", action="store_true", help="list serial ports and exit")
    parser.add_argument("--wait", type=float, default=1.5,
                        help="seconds to wait for each reply (default 1.5)")
    parser.add_argument("--boot-wait", type=float, default=5.0,
                        help="seconds to wait after opening the port, in case the Krake restarts (default 5)")
    parser.add_argument("--pause", action="store_true",
                        help="stop after each step that has something to watch")
    args = parser.parse_args()

    if serial is None:
        print("pyserial is not installed. Run: pip install pyserial")
        return 1

    if args.list:
        for info in serial.tools.list_ports.comports():
            print(f"{info.device:15} {info.description}")
        return 0

    if not args.port:
        parser.error("--port is required (use --list to see ports)")

    with serial.Serial(args.port, BAUD, timeout=0.1) as port:
        print(f"Opened {args.port} at {BAUD} baud. Waiting {args.boot_wait:.0f} s for the Krake...")
        time.sleep(args.boot_wait)
        port.reset_input_buffer()

        results = []
        firmware = "unknown"
        for check in CHECKS:
            ok, reply = run_check(port, check, args.wait, args.pause)
            results.append(ok)
            for line in reply.splitlines():
                if line.startswith("FW: "):
                    firmware = line[4:].strip()

    passed = sum(results)
    print(f"\nFirmware: {firmware}")
    print(f"{passed} of {len(results)} checks passed.")
    print("Record the firmware version, the date and this result in the run log (BoardChecks.md).")
    return 0 if passed == len(results) else 1


if __name__ == "__main__":
    sys.exit(main())
