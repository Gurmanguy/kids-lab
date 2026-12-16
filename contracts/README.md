# Contracts

What the platform and the device agree on. If the two sides follow these files, each can be built and tested on its own.

| File | What | Status |
|---|---|---|
| `device-profile.json` | **The only source for the screen's limits**: board, step time and control per game, file limits, input, palette, firmware space | v1, measured |
| `game-format.md` | The game file the platform sends | v1, in use |
| `whack-rules.md` | Whack-a-Mole: board, timing, WHEN/DO menu, game file | In use |
| `fly-rules.md` | The jumping bird: the step, actions, numbers, game file | In use |
| `snake-rules.md` | Snake: design, WHEN/DO menu, exact step behavior, fingerprint | In use |
| `symbols.md` | One symbol per idea, icon ids | v1 |
| `usb-protocol.md` | Sending games over the cable | In use |

**When a contract and the code disagree:** the platform and the device player are tested against each other (`docs/QA.md`, device tests), so first check what both really do, then fix the document or open a bug. Never leave both versions.

**Virtual device:** `tools/emulator.html` is an early model from before the screen arrived (a 12×10 Snake only, with estimated hardware numbers). It does **not** match today's contracts; the real check is the parity test on the screen.
