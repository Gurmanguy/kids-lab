# 04 · Architecture

How the whole system fits together: the platform in the browser, the screen on the device, and what they share.

Version 0.1 (draft) · Updated Dec 1, 2026

---

## 1. The system in one picture
```mermaid
flowchart LR
  subgraph Platform["Platform (browser)"]
    Editor["Block editor"]
    Content["Content: courses & levels (JSON)"]
    EngineJS["Grid engine (JS)"]
    Preview["Device preview 800x480"]
    Bridge["Send to screen (Web Serial)"]
  end
  subgraph Device["Device (Biti OS)"]
    USB["USB service"]
    Store["Game storage (LittleFS)"]
    Player["Grid engine (C++)"]
    UI["Screens: menu, my games, game"]
    Input["Input: buttons, swipe, tap"]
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
1. The kid builds a game in the **block editor**. Levels and allowed blocks come from **content files**.
2. The **JS grid engine** runs the game in the **device preview**, which looks exactly like the real screen.
3. **Send to screen** sends the game file over the USB cable.
4. On the device, the **USB service** saves the file to **storage**.
5. The **C++ grid engine** plays the game, reading **input** from the touch screen and drawing to the **screens**.

## 2. The five shared contracts
As long as both sides agree on these five, each side can be built separately.

| # | Contract | Defines | File |
|---|---|---|---|
| 1 | **Device profile** | Limits: grid size, speed, entities, colors, file size, controls | `contracts/device-profile.json` |
| 2 | **Game file format v1** | Title, design, control scheme, grid size, icons, blocks, version | `contracts/game-format.md` |
| 3 | **Block Book** | Exactly what every block does, so the JS and C++ implementations behave the same | `contracts/blocks.md` |
| 4 | **Icon set + palette** | ~30 icons at 32×32 and 16 colors, drawn identically on both sides | `contracts/icons/` |
| 5 | **USB protocol** | Commands: hello, list, put game, delete. Chunking, checksum, acknowledgements | `contracts/usb-protocol.md` |

## 3. Platform layers
| Layer | Job | Rule |
|---|---|---|
| **Content** | Courses and levels as data files | A new game is a new file, no code |
| **Editor** | Blocks, toolbox, Biti, build area | Reads content, writes a program |
| **Grid engine** | World, entities, variables, events, actions | No DOM, no real clock, integers only |
| **Seeded random** | xorshift32 PRNG | Same seed gives the same game |
| **Device preview** | Renders the grid and controls like the device | Uses the device palette and icons only |
| **Constraint checker** | Warns when a game exceeds the device profile | Runs on every change |
| **USB bridge** | Sends the game file | Chrome / Edge only (Web Serial) |

### Grid engine model
| Part | Contents |
|---|---|
| **World** | Grid (cols × rows), tick rate, seed |
| **Entities** | Named objects with x, y, icon, color (snake segments, fruit, basket, mole) |
| **Variables** | Up to 16 integers or directions |
| **Events** | game starts · every tick · button pressed · swipe · tile tapped · every N ticks |
| **Actions** | move entity · create entity · delete entity · set / change variable · game over · win · show message |
| **Questions** | compare · entity at tile · entities touching · random chance |

### Game file (sketch, v1)
```json
{
  "formatVersion": 1,
  "title": "הנחש המהיר",
  "controls": "dpad_split",
  "grid": { "cols": 12, "rows": 10, "tickPerSec": 6, "seed": 12345 },
  "design": { "palette": { "snake": 5, "board": 0 }, "foodIcon": "apple" },
  "program": [ { "event": "start", "body": [ ] }, { "event": "tick", "body": [ ] } ]
}
```

## 4. Device layers (Biti OS)
| Layer | Job |
|---|---|
| FreeRTOS + ESP-IDF / Arduino | Base (comes with the chip) |
| **Input service** | Touch → virtual buttons, swipes, tile taps. Input queue of 2 |
| **USB service** | Receives files per the protocol |
| **Storage** | `/games/*.json` on LittleFS |
| **Player** | Grid engine in C++, same rules as JS |
| **Renderer** | Redraws only the tiles that changed |
| **UI (LVGL)** | Boot, menu, my games, game, receive |

## 5. Keeping the platform and the device identical
**Golden tests**
1. Take 20 sample games.
2. For each, fix an input sequence and a seed.
3. Run N ticks and compute a **state fingerprint** (hash of entities, variables, score).
4. The JS fingerprint and the C++ fingerprint must match.

Requirements that make this possible: seeded random only, integers only, fixed tick order (input, brain, step, goal checks), one Block Book.

## 6. Out of scope for the POC
Battery, case, sound, Wi-Fi, multiplayer, AI at play time, accounts and cloud storage.
