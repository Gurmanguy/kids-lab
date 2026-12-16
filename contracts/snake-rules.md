# Snake · Rule menu

This is the contract for the Snake game: what the kid can build, and exactly what each piece does.
The platform (JS) and the device (C++) both implement this document, and nothing else.

Status: **in use**. It describes what both engines really do today (`snakeEngineStep` in `platform/index.html`, `device/player/snake_eng.h`). Pieces marked **not built** are ideas: the device accepts their ids but does nothing with them, and the platform never sends them.

---

## 1. The idea in one picture
A Snake game is three layers:

| Layer | Who decides | Examples | Can the kid break it? |
|---|---|---|---|
| **Template** (fixed) | We do, once, in optimized code | Moving the snake, drawing, the body list, collisions, food placement, buttons | No |
| **Design** (settings) | The kid picks from fixed options | Name, arena, color, food, obstacles | No, every option is valid |
| **Rules** (rule table) | The kid builds them as WHEN → DO rows | "When the head touches food → +1 point, grow by 1, new food" | No, see §6 "Always playable" |

Only the design and the rules travel to the device (a few hundred bytes). The template is already on the device.

## 2. Design (settings)
| Setting | Hebrew label | Options | Default |
|---|---|---|---|
| `title` | שם המשחק | Text, up to 20 characters (stored at the top of the file, `game-format.md`) | "הנחש שלי" |
| `snakeColor` | צבע הנחש | The platform offers cyan, mint, orange, pink (the device also draws purple and yellow) | cyan |
| `food` | האוכל | The platform offers apple, cherry, diamond (the device also draws coin and heart; star is the score symbol) | apple |
| `shape`, `speed`, `startLength` | — | **Not built as choices.** The file always says round, 3 and 3, and the device doesn't read them | round, 3, 3 |
| `walls` | קירות | **Not built.** Always off: the snake comes out the other side. (The plan: the kid turns walls on and adds a `touch_wall` rule) | off |
| `controls` | שליטה | Swipe anywhere on the screen (the device has no buttons); keyboard arrows on the platform | — |
| `arena` | הזירה | `jungle` (ג׳ונגל, trees), `desert` (מקדש במדבר, pillars), `neon` (עיר ניאון, neon blocks), `space` (חלל, asteroids): the background and a ready obstacle layout (§2.1) | `jungle` |
| `obstacles` | המכשולים שלי | The arena's layout, changed tile by tile by the kid (§2.1) | the arena's layout |

### 2.1 Obstacles: the kid builds the map
In mission 1 the kid picks an **arena**, which comes with its own obstacle layout (12 tiles), drawn in the arena's style: trees, temple pillars, neon blocks or asteroids. With "צייר מכשולים" he taps board tiles to add or remove obstacles; "חזרה לזירה המקורית" restores the layout, "נקה מכשולים" clears it.
- The board is **20×11** (the device's full screen, 40 px tiles).
- Up to **20** obstacle tiles, in the editor and in the file.
- A tile that would close off part of the board is refused, so every free tile can always be reached.
- **How they look:** missions 2–5 grey and see-through (the snake passes over them), mission 6 they glow while the kid is building (not while the game plays) until he writes a `touch_obstacle` rule, then normal.
- The **start row** (row 5) stays clear (§10.1). The editor won't let the kid paint there, so the game can always start.
- Food is never placed on an obstacle.
- Touching an obstacle fires `touch_obstacle`. Like the body, **nothing happens unless the kid adds a rule** (for example "כשהראש נוגע במכשול → סוף המשחק" or "→ נקודות −1").
- Stored as a list of tiles: `"obstacles": [[5,2],[5,3],[5,4]]`.

## 3. The step: fixed phases
Every game step runs the same phases in the same order. The kid never orders the phases, only the rules inside a phase.
This answers most of **D4 (order of actions)**: the order that broke level 5 is now fixed by the template.

| # | Phase | Hebrew title in the editor | What runs |
|---|---|---|---|
| 1 | Input | כשלוחצים | Rules triggered by a button or swipe since the last step (queue of 2) |
| 2 | Brain | המוח של הנחש | Rules that decide where to turn (autoplay levels only) |
| 3 | Move | הנחש זז | Template: the head moves one tile; the tail follows unless the snake is growing |
| 4 | Touch | כשנוגעים | Rules for touching food, a wall, an obstacle, or the body, in that order |
| 5 | Every step | בכל צעד | Rules that run every step |
| 6 | Checks | בדיקות | Score and length conditions (win, speed up...) |

Inside a phase, rules run top to bottom, and the editor numbers them 1, 2, 3.

## 4. WHEN (triggers)
Each rule has exactly one trigger. There are no extra conditions and no nesting.
The platform's own code calls the food triggers `food_up/down/left/right`; they are renamed to the ids below when the file is built.

| ID | Hebrew (as the kid sees it) | Phase | Meaning |
|---|---|---|---|
| `start` | כשהמשחק מתחיל | — | **Not built** |
| `press_up/down/left/right` | כשלוחצים ↑ / ↓ / ← / → | 1 | The button was pressed, or the board was swiped, in that direction |
| `food_dir_up/down/left/right` | אם האוכל למעלה / למטה / מימין / משמאל | 2 | The food is in that direction from the head |
| `danger_ahead` | אם יש סכנה לפניי | 2 | The next tile is the body or an obstacle |
| `main_up/down/left/right` | האוכל בעיקר למעלה / למטה / מימין / משמאל | 2 | **Not used today:** made only by training, in the mission "the snake learns from you", which was removed on Dec 15, 2026. Both engines still run them. The food is mostly in that direction: the larger of the x and y distances decides |
| `touch_food` | כשהראש נוגע באוכל | 4 | The head is on the food tile |
| `touch_wall` | כשהראש נוגע בקיר | — | **Not built** (there are no walls) |
| `touch_obstacle` | כשהראש נוגע במכשול | 4 | The head is on an obstacle tile the kid placed |
| `touch_body` | כשהראש נוגע בגוף | 4 | The head is on a body tile |
| `every_step` | בכל צעד | 5 | Every step |
| `every_n` | כל N צעדים | — | **Not built** in Snake |
| `score_at` | כשהנקודות מגיעות ל-N | 6 | When the score passes from under N to N or more (N = 3, 5, 10, 15, 20) |
| `length_at` | כשהאורך מגיע ל-N | 6 | When the length (with growth still to come) passes from under N to N or more (N = 5, 8, 10) |

**Extra conditions (`if`) are not built.** The idea was one per rule: `score ≥ N`, `length ≥ N`, `speed < N`.

## 5. DO (actions)
A rule has 1–3 actions, run left to right in reading order (right to left in Hebrew).

| ID | Hebrew | What it does | Limits |
|---|---|---|---|
| `turn_up/down/left/right` | פנה ↑ / ↓ / ← / → | Sets the next direction. Asking to go straight back is ignored (no U-turn into yourself) | — |
| `turn_safe` | פנה לכיוון בטוח | Picks a direction with no body or obstacle, usually the one closer to the food (§10.3) | — |
| `score_add` | נקודות +1 | Adds 1 to the score | Always 1 in Snake; score 0–999 |
| `score_sub` | נקודות −1 | Subtracts 1 | Never below 0 |
| `grow` | הגוף גדל ב-1 | The tail stays in place for one step | No limit except the board |
| `shrink` | הגוף קטן ב-1 | Removes one tail tile | Never below 2 |
| `food_new` | אוכל במקום חדש | Moves the food to a random free tile (seeded random) | — |
| `speed_up` | מהירות +1 | The next speed level (§10.5) | Starts at 3, up to 8 |
| `speed_down` | מהירות −1 | **Not built** | — |
| `game_over` | סוף המשחק | Ends the game: "המשחק נגמר" + score | — |
| `win` | ניצחון! | Ends the game with a win screen | — |
| `message` | הודעה: … | Shows a short message for about 1.5 seconds | Up to 40 characters |

## 6. Always playable (the template's safety net)
The kid can build almost anything, and the game still works:
- **There is always food:** it stays on the board until a rule moves it.
- **No walls** → the snake comes out the other side.
- **Touching the body with no rule** → nothing happens (the snake passes through). It ends the game only when the kid adds that rule. *(Decided.)*
- **No input rules** → the buttons do nothing. The kid builds the controls ("כשלוחצים ↑ → פנה ↑"), as in missions 2 and 3. It's part of the math and code thinking. *(Decided.)*
- **Numbers are clamped** to the limits above (score, speed, shortest length), so no rule can produce an invalid state.

## 7. Limits (from the device profile)
- Up to **24 rules**, up to **3 actions** per rule, no extra conditions, no nesting
- Board **20×11**; speed levels 3–8, about 2.5 to 8.3 steps per second (§10.5)
- The whole file, with its text pictures, at most 16 KB

## 8. How it is stored
A complete example is in `game-format.md` §5.

**Seeds:** every new game uses its own seed (the platform counts games), and the **first food** is also placed from the seed. The same seed always gives the same game. `turn_safe` usually takes the safe direction closest to the food, and 1 time in 4 (from the seed) another safe direction, so a self-playing snake never circles forever.

## 9. How the current course maps to this
| Current level | Becomes |
|---|---|
| 1 Design | Design settings (§2), including building the obstacle map (§2.1) |
| 2–6 "Building the engine" | **Rules, like the rest of the game** (decided, replaces the x/y lessons). Each mission adds rules in the fixed phases: 2 controls ↑→, 3 ↓← (no U-turn), 4 eating, 4 also wins at 5 points, 5 growing + game over on the body (old 5 and 6 merged), 6 obstacles (`touch_obstacle` → game over or points −1). x, y and length are still seen in game memory and on the board's axes |
| 7–8 "Teaching the snake" (brain) | Brain rules (phase 2): `food_dir_*`, `danger_ahead`, `turn_*`, `turn_safe`. These are plain rules, not AI. Mission 8: the safety rule must be last in the brain (▲▼ to order); win at 15. *(A race against Biti is planned as a separate feature: `projects/snake/features/race-against-biti.md`.)* |
| 9 "The snake learns from you" | **Removed** on Dec 15, 2026. Snake ends at mission 8, with sending the game to the screen. (It learned from examples on the platform only, with no AI service.) |

The reference flow of every mission (intro, predict, hint, concept, nudges, goals, win) is in `platform/index.html` and is checked by `docs/QA.md`.

## Questions, all settled
1. ~~Touching the body~~: only when the kid adds the rule *(decided)*
2. ~~Arrows~~: the kid builds the controls, as today *(decided)*
3. ~~Engine levels~~: taught with rules, not x/y lessons *(decided, changed from "platform-only lessons")*
4. **Order of actions (decided):** order inside a loop is too hard to leave to the kid.
   - In the games, the fixed phases (§3) handle it.
   - The engine missions use the same fixed phases, so there are no separate slots.
   - Order inside a phase still matters and is taught once, in mission 8: the safety rule must be the last brain rule.
   - No separate "order" level.

---

## 10. Exact behavior (what JS and C++ must do identically)
Everything below is integer-only and deterministic: the same game file, seed and inputs always give the same result. The parity test proves it (`docs/QA.md`, D-PAR).

### 10.1 Start
1. The board is 20 columns (x 0–19, left to right) × 11 rows (y 0–10, top to bottom). Directions are never mirrored for Hebrew.
2. The snake is 3 tiles long on row **y = 5**, heading **right**: head (2,5), then (1,5) and (0,5).
3. **Start zone** (always clear of obstacles): the **whole start row** (row 5).
4. Score 0, step 0, nothing left to grow, speed 3, random state = `seed`.
5. The first food is placed (§10.4).

### 10.2 One step
```
1 INPUT   take the OLDEST press from the queue, if any; run every rule whose trigger is that press
2 BRAIN   run every food_dir_* / danger_ahead / main_* rule whose condition is true (seen from the head)
3 MOVE    dir = next; the head moves one tile, wrapping around the board
          if there is growth left: one less to grow, and the tail stays; otherwise the tail follows
          step += 1
4 TOUCH   in this order; each trigger is checked once, when its turn comes:
          touch_food      (the head's new tile == food)
          touch_obstacle  (the head is on an obstacle)
          touch_body      (the head is on any other snake tile)
5 EVERY   every_step rules
6 CHECKS  score_at / length_at rules: the value was under N when the step began and is now N or more
```
- Inside a phase, rules run in file order (the editor's numbers 1, 2, 3…), and each rule's actions run in order.
- `game_over` or `win` stops the step immediately; nothing after it runs.
- `score_at` can fire again: if the score drops under N and comes back, the rule runs again.

### 10.3 Turning and input
- The input queue holds at most **2** presses (a swipe or an arrow key). A third press while it is full is dropped. Each step takes **one** press, so two quick presses turn on two consecutive steps.
- `turn_X` sets `next = X`, **unless** X is the opposite of the current `dir` (no U-turn into yourself). Then it is ignored.
- `turn_safe`: look at up, down, left, right (in that order); skip the opposite of `dir`; skip a direction whose next tile is an obstacle or a snake tile (not counting the tail when nothing is left to grow). If none is safe, `next` doesn't change. Sort the rest by distance to the food (|dx| + |dy|, measured with wrap-around); on a tie, the current `next` comes first, then the order above. Usually take the first. When there is more than one, draw a random number, and 1 time in 4 take one of the others (a second draw), so a self-playing snake never circles forever.
- `danger_ahead` is true when the tile in direction `next` is one `turn_safe` would skip.

### 10.4 Random and food
- Random numbers come from **xorshift32** only: `x ^= x << 13; x ^= x >>> 17; x ^= x << 5` on an unsigned 32-bit `x`, and a number below n is `x % n`.
- To place food: draw x (`% 20`), then y (`% 11`). If the tile is taken (snake, obstacle, or the food's current tile), draw both again, up to 500 times; after that use (0,0).
- **Seeds:** every new game on the platform uses its own seed, and the first food comes from it too.

### 10.5 Timing: speed is a level, not steps per second
A step takes `max(110, 560 − 55 × speed)` milliseconds, the same on the platform and the device. The snake starts at speed 3.

| Speed | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|
| ms per step | 395 | 340 | 285 | 230 | 175 | 120 |
| Steps per second | 2.5 | 2.9 | 3.5 | 4.3 | 5.7 | 8.3 |

The device draws right after a screen refresh (39 per second). Timing never affects the game logic or the fingerprint. *(An early plan counted steps in screen refreshes instead; it was not built.)*

### 10.6 Numbers and limits
Score 0–999 · length at least 2 · speed 3–8.

### 10.7 Fingerprint (for the parity test)
The state is written as one line of text and hashed with **FNV-1a 32-bit**. The test compares it every 25 steps.
`x,y;x,y;…|food x,food y|score|speed|left to grow|dir|next|over won|steps` (snake tiles from head to tail; over and won are 0 or 1 with nothing between them). The code: `stateKey` on the platform, `sKey` on the device.
