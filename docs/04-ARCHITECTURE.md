# 04 · Architecture

How the whole system fits together: the platform in the browser, the screen on the device, and what they share.

Version 1 · Updated Dec 16, 2026 to match what is built

---

## 1. The system in one picture
```mermaid
flowchart LR
  subgraph Platform["Platform (browser)"]
    Editor["Rule editor"]
    Content["Content: missions per game"]
    EngineJS["Game engines (JS)"]
    Preview["Device preview 800x480"]
    Bridge["Send to screen (Web Serial)"]
  end
  subgraph Device["Device (Biti OS)"]
    USB["USB service"]
    Store["Game storage (microSD card)"]
    Player["Game engines (C++)"]
    UI["Screens: my games, game, receive"]
    Input["Input: swipe, tap"]
  end
  Content --> Editor
  Editor --> EngineJS
  EngineJS --> Preview
  Editor --> Bridge
  Bridge -- "USB cable" --> USB
  USB --> Store
  Store --> Player
  Input --> Player
  Player --> UI
```

**In words:**
1. The kid builds a game in the **rule editor** (WHEN → DO). The missions say which pieces are available.
2. The game's **JS engine** runs the game in the **device preview**, which looks exactly like the real screen.
3. **Send to screen** sends the game file over the USB cable.
4. On the device, the **USB service** saves the file to **storage**.
5. The same game's **C++ engine** plays the game, reading **input** from the touch screen and drawing to the **screens**.

## 2. The shared contracts
As long as both sides agree on these, each side can be built separately. The list and their status: `contracts/README.md`.

| # | Contract | Defines | File |
|---|---|---|---|
| 1 | **Device profile** | The screen's limits: board, step time and control per game, file limits, palette | `contracts/device-profile.json` |
| 2 | **Game file format v1** | What the platform sends | `contracts/game-format.md` |
| 3 | **Rules, one file per game** | Exactly what every piece does, so JS and C++ behave the same | `contracts/snake-rules.md`, `whack-rules.md`, `fly-rules.md` |
| 4 | **Symbols + palette** | One symbol per idea; 16 colors for the device's interface | `contracts/symbols.md`, the device profile |
| 5 | **USB protocol** | hello, list, put, chunk, done, delete, with a checksum | `contracts/usb-protocol.md` |

## 3. The platform (`platform/index.html`, one file)
| Part | Job | Rule |
|---|---|---|
| **Missions** | Each game's missions, goals, hints and reference answers | Checked by the QA (`docs/QA.md`) |
| **Editor** | Rule rows, the pieces panel, Biti | Writes the kid's rules |
| **Engines** | One per game: `snakeEngineStep`, `whEngineStep`, `flyEngineStep` | No DOM, no real clock |
| **Seeded random** | xorshift32 | Same seed gives the same game |
| **Device preview** | Draws the game as the screen shows it | The game art lives here, and is exported to the device |
| **File check** | Refuses a file the device wouldn't accept | Runs before every send |
| **USB bridge** | Sends the game file | Chrome / Edge only (Web Serial) |

There is no shared "grid engine": each game has its own step, its own triggers and its own actions.

## 4. The device (Biti OS, `device/player/`)
| Layer | Job |
|---|---|
| Arduino core for ESP32 | Base |
| **Touch** (`player.ino`) | Swipes and taps, a short queue per game |
| **USB** (`proto.h`) | Receives files per the protocol |
| **Storage** (`menu.h`) | Game files on the microSD card, never the internal flash |
| **Engines** (`*_eng.h`) | Line-by-line ports of the platform's engines |
| **Views** (`view_*.h`) | Draw only what changed, right after a screen refresh |
| **Screens** (`menu.h`) | My games, the list with delete, receive. Drawn by our own code, no UI library |

## 5. Keeping the platform and the device identical
**The parity test** (`docs/QA.md`, device tests)
1. The platform plays every mission's reference answer with a fixed seed and records the touches.
2. The same file is sent to the screen, which runs it with the same touches.
3. Every 25 steps both sides compute a **state fingerprint**, and they must match.

What makes this possible: seeded random only, whole numbers (one exception, see `whack-rules.md`), a fixed order in every step, and one rules file per game.

## 6. Out of scope for the POC
Battery, case, sound, Wi-Fi, multiplayer, AI at play time, accounts and cloud storage.
