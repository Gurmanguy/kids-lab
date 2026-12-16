# 02 · Guidelines

How we work on content, UI, code, and testing.
This document binds all of us. If something doesn't fit it, we change the document on purpose. We don't work around it.

Version 0.2 · Updated Dec 16, 2026

---

## 1. Core principles
1. **The device sets the limits.** Every idea is checked against `contracts/device-profile.json` (explained in `01-DEVICE-CONSTRAINTS.md`) before it is built.
2. **The user is 8–12 years old** (the POC: 8–10). If a screen needs a teacher to explain it, it is too complicated.
3. **One concept per level.** Each level teaches exactly one new thing.
4. **The kid builds; the kid does not just assemble.** Keep hidden "magic" to a minimum. Anything hidden is explained in "What does this mean?".
5. **What the kid builds is data, not code.** The game file says which template, settings and rules. Today each new game still needs its own engine, on the platform and on the device.
6. **What runs in the browser runs the same on the device.** Determinism, one rules file per game, the parity test.

## 2. Writing content (courses and levels)
**Course structure** (every game follows these 4 parts, in order; 8–9 missions)
1. **Design**: mission 1 is design only (name, arena, character or colors)
2. **First rules**: one concept per mission
3. **A real game**: points, an end, hearts or time, a speed-up
4. **Finish**: the last mission sends the game to the screen

**Level structure** (the full flow and its checks are in `QA.md` §1–2)
| Field | Rule |
|---|---|
| `title` | 2–3 words |
| `text` (the task) | Max **2 sentences**: what you see and what to do |
| `concept` | One concept: Hebrew word + code word + max 3-sentence explanation |
| `goals` | **1–4 goals**, each checked automatically and visible to the kid |
| `hint` | One hint that points the way without giving away the full solution |
| `newIds` | **1–3 new pieces** is the target; a few missions have up to 5 |
| `starter` | Exactly what the kid built in earlier missions; phases the mission doesn't work on are folded |
| `solution` | **Reference solution** (used by automated tests) |

**Language and tone** (kid-facing text is always Hebrew)
- Simple Hebrew, direct address ("גרור", "הוסף"), short sentences.
- Words from the kid's world: "קופסה" (box), "צעד" (step), "משבצת" (tile). Code words appear only next to them.
- A failure message says **what happened + what to try**, never blame. Example: "הראש יצא מהלוח! איזה קיר חסר?"
- A success message says **what the kid just built**. Example: "בנית את זה עם רשימה!"
- No English jargon in the main text.

**Blocks**
- A block reads like a Hebrew sentence ("אם הראש על האוכל").
- The code keyword is highlighted (`אם` = `if`).
- A variable is a **colored tag** with a fixed color per variable.
- A new block enters the Block Book only if: 1) it can also be implemented in C++ on the device, 2) it fits the constraints, 3) it can be explained in one sentence. (The "Block Book" is each game's rules file in `contracts/`.)

## 3. Platform UI
- **Right-to-left** everywhere.
- **3 fixed areas**: game (right), build area (center), tasks + robot + toolbox (left).
- **Clean build area**: no maps, tags, or extra text. Delete and fold buttons appear on hover only.
- **Programmer mode** toggles code keywords and the JavaScript view. Off by default.
- **Focused toolbox**: "New in this level" + "You'll also need". Everything else sits behind "All blocks".
- **Biti explains**: every explanation goes through the robot (task · what does this mean · tip).
- **Device preview**: the game the kid sees looks exactly like the real screen.
- **Diagrams and steps**: use numbered lists and tables, not chains of arrows. Arrows read in opposite directions in Hebrew and English and confuse people.
- Respect `prefers-reduced-motion`.

## 4. Device UI
See `01-DEVICE-CONSTRAINTS.md` §3–4. In short: big targets, instant feedback, and redraw only what changed.

## 5. Code
**Repo layout:** see the table in the main `README.md`. The platform is one file, `platform/index.html`; the device player is `device/player/`.

**Rules**
- **The engine has no UI**: input in, state out. No DOM, no real clock.
- **Every contract change bumps a version** (`formatVersion`). The device politely rejects files it does not know.
- **No** `Math.random` in game logic, only the shared PRNG.
- **Integers only** in game logic (Whack-a-Mole's mole time is the one exception).
- Every block = a JS implementation + a C++ implementation + a parity case.
- Code identifiers in English. Kid-facing text in Hebrew, from one strings file.
- **Docs, contracts, and code comments are written in English.**

## 6. Testing
| Type | When | What |
|---|---|---|
| **Reference solutions** | Every change | Every level passes with its reference solution |
| **Constraint checker** | Every content change | No game exceeds the device profile |
| **Parity test** | Every engine change | Same game + input + seed gives the same fingerprint in JS and C++ |
| **Simulation** | Levels with randomness | 100 runs, reference solution succeeds in over 95% |
| **Kids** | Before every freeze | 2–3 kids, fixed script, note where they got stuck |
| **In hand** | Every device build | Smoothness, buttons, readability at arm's length |

## 7. Approvals and changes
- Every approval (🎨 / ✅ / 🔒) is logged in `00-ACTIONS.md` with its date.
- **After a freeze**: bug fixes only. A design or content change needs an explicit request and a new date.
- Feedback arrives as a screenshot + one sentence (what doesn't work and why).

## 8. Kids, privacy, and safety
- No personal data collection. Today nothing is saved between visits. When accounts come: first name only.
- No internet on the device.
- AI requests (future) are filtered and contain no identifying details.
- Battery (future): only with a protection circuit, inside a closed case.
