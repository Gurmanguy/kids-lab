# Contracts

What the platform and the device agree on. If the two sides follow these files, each can be built and tested on its own.

| File | What | Status |
|---|---|---|
| `device-profile.json` | The screen's limits, layout B, palette | Draft v1 |
| `game-format.md` | The game file the platform sends | Draft v1 |
| `snake-rules.md` | Snake: design, WHEN/DO menu, exact step behavior, fingerprint | Draft v0.2 |
| `symbols.md` | One symbol per idea, icon ids | Draft v1 |
| `usb-protocol.md` | Sending games over the cable | Draft v0.1 |
| `examples/` | Example game files | — |

**Reference implementation:** `platform/emulator.html` runs a game file exactly as these contracts describe. The C++ player must give the same fingerprints for the same file, seed and inputs.
