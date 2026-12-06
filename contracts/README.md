# Contracts

What the platform and the device agree on. If the two sides follow these files, each can be built and tested on its own.

| File | What | Status |
|---|---|---|
| `device-profile.json` | The screen's limits, layout B, palette | Draft v1 |
| `game-format.md` | The game file the platform sends | Draft v1 |
| `whack-rules.md` | Whack-a-Mole: board, timing, WHEN/DO menu, game file | Draft v0.1 |
| `snake-rules.md` | Snake: design, WHEN/DO menu, exact step behavior, fingerprint | Draft v0.2 |
| `symbols.md` | One symbol per idea, icon ids | Draft v1 |
| `usb-protocol.md` | Sending games over the cable | Draft v0.1 |
| `examples/` | Example game files | — |

**Virtual device:** `tools/emulator.html` runs a game file exactly as these contracts describe, on a model of the real hardware (refresh rate, memory bandwidth, draw costs, storage, USB). It shows whether content will run smoothly, and how long sending and opening a game take. The C++ player must give the same fingerprints for the same file, seed and inputs. On Day 1 the model's estimates are replaced with measured values.
