# Snake · Rule menu (Block Book v0.2, draft for review)

This is the contract for the Snake game: what the kid can build, and exactly what each piece does.
The platform (JS) and the device (C++) both implement this document, and nothing else.

Status: **draft, waiting for your review**. Questions for you are marked **❓**.

---

## 1. The idea in one picture
A Snake game is three layers:

| Layer | Who decides | Examples | Can the kid break it? |
|---|---|---|---|
| **Template** (fixed) | We do, once, in optimized code | Moving the snake, drawing, the body list, collisions, food placement, buttons | No |
| **Design** (settings) | The kid picks from fixed options | Name, colors, food icon, speed, walls on or off | No, every option is valid |
| **Rules** (rule table) | The kid builds them as WHEN → DO rows | "When the head touches food → +1 point, grow by 1, new food" | No, see §6 "Always playable" |

Only the design and the rules travel to the device (a few hundred bytes). The template is already on the device.

## 2. Design (settings)
| Setting | Hebrew label | Options | Default |
|---|---|---|---|
| `title` | שם המשחק | Text, up to 20 characters (stored at the top of the file, `game-format.md`) | "הנחש שלי" |
| `snakeColor` | צבע הנחש | Palette colors: cyan, mint, purple, orange, pink, yellow | cyan |
| `food` | האוכל | apple, cherry, diamond, coin, heart (star is the score symbol) | apple |
| `shape` | צורת הנחש | round, square, pixel | round |
| `speed` | מהירות | 2–8 steps per second | 4 |
| `startLength` | אורך התחלה | 2–5 | 3 |
| `walls` | קירות | off (the snake comes out the other side) / on (the board edge blocks the snake) | **off**. The kid adds walls by turning them on, then adds a `touch_wall` rule to decide what happens *(decided)* |
| `controls` | שליטה | Swipe anywhere on the screen (the device has no buttons); keyboard arrows on the platform | — |
| `arena` | הזירה | `jungle` (ג׳ונגל, trees), `desert` (מקדש במדבר, pillars), `neon` (עיר ניאון, neon blocks), `space` (חלל, asteroids): the background and a ready obstacle layout (§2.1) | `jungle` |
| `obstacles` | המכשולים שלי | The arena's layout, changed tile by tile by the kid (§2.1) | the arena's layout |

### 2.1 Obstacles: the kid builds the map
In mission 1 the kid picks an **arena**, which comes with its own obstacle layout (8 tiles), drawn in the arena's style: trees, temple pillars, neon blocks or asteroids. With "צייר מכשולים" he taps board tiles to add or remove obstacles; "חזרה לזירה המקורית" restores the layout, "נקה מכשולים" clears it.
- The board is **20×11** (the device's full screen, 40 px tiles). Each arena comes with 12 obstacles.
- Up to **20** obstacle tiles in the editor (the file format allows 20; the device limit is 64 things: snake up to 40, food 1, obstacles 20).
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
Each rule has exactly one trigger and at most one extra condition. There is no nesting.

| ID | Hebrew (as the kid sees it) | Phase | Meaning |
|---|---|---|---|
| `start` | כשהמשחק מתחיל | before step 1 | Once, when the game starts |
| `press_up/down/left/right` | כשלוחצים ↑ / ↓ / ← / → | 1 | The button was pressed, or the board was swiped, in that direction |
| `food_dir_up/down/left/right` | אם האוכל למעלה / למטה / מימין / משמאל | 2 | The food is in that direction from the head |
| `danger_ahead` | אם יש סכנה לפניי | 2 | The next tile is a wall (when walls are on), the body or an obstacle |
| `main_up/down/left/right` | האוכל בעיקר למעלה / למטה / מימין / משמאל | 2 | **Made only by training (mission 9), never dragged.** The food is mostly in that direction: the larger of the x and y distances decides |
| `touch_food` | כשהראש נוגע באוכל | 4 | The head is on the food tile |
| `touch_wall` | כשהראש נוגע בקיר | 4 | Walls are on and the head left the board |
| `touch_obstacle` | כשהראש נוגע במכשול | 4 | The head is on an obstacle tile the kid placed |
| `touch_body` | כשהראש נוגע בגוף | 4 | The head is on a body tile |
| `every_step` | בכל צעד | 5 | Every step |
| `every_n` | כל N צעדים | 5 | Every N steps (N = 5, 10, 20) |
| `score_at` | כשהנקודות מגיעות ל-N | 6 | Once, when the score first reaches N (N = 3, 5, 10, 15, 20) |
| `length_at` | כשהאורך מגיע ל-N | 6 | Once, when the length first reaches N |

**Extra condition (optional, one per rule):** `score ≥ N`, `length ≥ N`, `speed < N`. Example: "כשהראש נוגע באוכל, **אם** הנקודות ≥ 10 → מהירות +1".

## 5. DO (actions)
A rule has 1–3 actions, run left to right in reading order (right to left in Hebrew).

| ID | Hebrew | What it does | Limits |
|---|---|---|---|
| `turn_up/down/left/right` | פנה ↑ / ↓ / ← / → | Sets the next direction. Asking to go straight back is ignored (no U-turn into yourself) | — |
| `turn_safe` | פנה לכיוון בטוח | Picks a direction with no wall or body, preferring the one closer to the food | — |
| `score_add` | נקודות +N | Adds N to the score | N = 1, 2, 5; score 0–999 |
| `score_sub` | נקודות −N | Subtracts N | Never below 0 |
| `grow` | הנחש גדל ב-N | The tail stays in place for N steps | Length up to 40 |
| `shrink` | הנחש קטן ב-N | Removes N tail tiles | Never below 2 |
| `food_new` | אוכל במקום חדש | Moves the food to a random free tile (seeded random) | — |
| `speed_up` / `speed_down` | מהירות +1 / −1 | Changes steps per second | Stays within 2–8 |
| `game_over` | סוף המשחק | Ends the game: "המשחק נגמר" + score | — |
| `win` | ניצחון! | Ends the game with a win screen | — |
| `message` | הודעה: … | Shows a short message for 2 seconds | Up to 40 characters |

## 6. Always playable (the template's safety net)
The kid can build almost anything, and the game still works:
- **No food on the board** after a step → the template places food (so a game never gets stuck).
- **Walls on** → the snake can't leave the board. When it pushes into the edge it **stops** (it doesn't move that step) and `touch_wall` fires. The game ends only if the kid adds that rule, the same principle as the body and obstacles. *(Decided.)*
- **Walls off** → the snake comes out the other side; `touch_wall` never fires.
- **Touching the body with no rule** → nothing happens (the snake passes through). It ends the game only when the kid adds that rule. *(Decided.)*
- **No input rules** → the buttons do nothing. The kid builds the controls ("כשלוחצים ↑ → פנה ↑"), as in today's level 3. It's part of the math and code thinking. *(Decided.)*
- **All numbers are clamped** to the limits above, so no rule can produce an invalid state.

## 7. Limits (from the device profile)
- Up to **24 rules**, up to **3 actions** per rule, **1** extra condition per rule, no nesting
- Board **12×10**, **2–8** steps per second
- Rule table + design **under 2 KB** in the game file (the format allows 16 KB)

## 8. How it is stored (example)
```json
{
  "formatVersion": 1, "template": "snake", "templateVersion": 1,
  "id": "g-demo02", "title": "הנחש המהיר",
  "design": { "snakeColor": "cyan", "food": "apple", "shape": "round", "speed": 4, "startLength": 3, "walls": true,
              "obstacles": [[5,2],[5,3],[5,4],[8,6],[8,7]] },
  "seed": 12345,
  "rules": [
    { "when": "press_up", "do": [["turn_up"]] },
    { "when": "touch_food", "do": [["score_add", 1], ["grow", 1], ["food_new"]] },
    { "when": "touch_food", "if": ["score_ge", 10], "do": [["speed_up"]] },
    { "when": "touch_body", "do": [["game_over"]] },
    { "when": "touch_obstacle", "do": [["score_sub", 1], ["food_new"]] },
    { "when": "score_at", "n": 20, "do": [["win"]] }
  ]
}
```

**Seeds:** every new game uses its own seed (the platform counts games), and the **first food** is also placed from the seed. The same seed always gives the same game. `turn_safe` usually takes the safe direction closest to the food, and 1 time in 4 (from the seed) another safe direction, so a self-playing snake never circles forever.

## 9. How the current course maps to this
| Current level | Becomes |
|---|---|
| 1 Design | Design settings (§2), including building the obstacle map (§2.1) |
| 2–6 "Building the engine" | **Rules, like the rest of the game** (decided, replaces the x/y lessons). Each mission adds rules in the fixed phases: 2 controls ↑→, 3 ↓← (no U-turn), 4 eating, 5 growing + game over on the body + win at 10 (old 5 and 6 merged), 6 obstacles (`touch_obstacle` → game over or points −1). x, y and length are still seen in game memory and on the board's axes |
| 7–8 "Teaching the snake" (brain) | Brain rules (phase 2): `food_dir_*`, `danger_ahead`, `turn_*`, `turn_safe`. These are plain rules, not AI. Mission 8: the safety rule must be last in the brain (▲▼ to order); win at 15. *(A race against Biti is planned as a separate feature: `projects/snake/features/race-against-biti.md`.)* |
| 9 "The snake learns from you" | **Kept** (decided). Learning from examples, on the platform only, no AI service: the kid plays, each press is saved with what the snake saw (where the food mainly is), training keeps the most common press per situation and turns it into brain rules (`main_*`, below). Fits D1: no generative AI, no server |

The reference flow of every mission (intro, predict, hint, concept, nudges, goals, win) is in `platform/index.html` and is checked by `docs/QA.md`.

## Questions for you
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
Everything below is integer-only and deterministic: the same game file, seed and inputs always give the same result.

### 10.1 Start
1. The board is 12 columns (x 0–11, left to right) × 10 rows (y 0–9, top to bottom). Directions are never mirrored for Hebrew.
2. The snake starts on row **y = 5**, heading **right**. The head is at x = `startLength − 1` and the body runs left: for length 3 the tiles are (2,5), (1,5), (0,5). *(Aligned with the platform design.)*
3. **Start zone** (always clear of obstacles): the **whole start row** (row 5).
4. Score 0, step 0, `growPending` 0, random state = `seed` (if 0, use 1).
5. The template places the food (§10.4).
6. `start` rules run, in file order.

### 10.2 One step
```
step += 1
1 INPUT   if the input queue is not empty: take the OLDEST press; run every rule whose trigger is that press
2 BRAIN   run every food_dir_* / danger_ahead rule whose condition is true (looking from the head, toward `next`)
3 MOVE    dir = next
          target = head + dir
          walls off: wrap target around the board
          walls on and target is off the board: hitWall = true, the snake does not move this step
          otherwise: add target as the new head; if growPending > 0 then growPending -= 1, else remove the tail
4 TOUCH   in this order; each trigger is checked once, when its turn comes:
          touch_food      (head == food)
          touch_wall      (hitWall)
          touch_obstacle  (head is on an obstacle)
          touch_body      (head is on any other snake tile)
5 EVERY   every_step rules, then every_n rules where step % N == 0
6 CHECKS  score_at / length_at rules, each fires once, the first step its value is >= N
7 SAFETY  if there is no food, place food (§10.4)
```
- Inside a phase, rules run in file order (the editor's numbers 1, 2, 3…), and each rule's actions run in order.
- An extra condition (`if`) is checked when the rule's turn comes, with the current values.
- `game_over` or `win` stops the step immediately; nothing after it runs.

### 10.3 Turning and input
- The input queue holds at most **2** presses (button or swipe). A third press while it is full is dropped. Each step takes **one** press, so two quick presses turn on two consecutive steps.
- `turn_X` sets `next = X`, **unless** X is the opposite of the current `dir` and the snake is longer than 1 (no U-turn into yourself). Then it is ignored.
- `turn_safe`: look at up, right, down, left (in that order); skip the opposite of `dir`; skip a direction whose next tile is an obstacle, a snake tile (not counting the tail when `growPending` is 0), or (walls on) off the board. Of the rest, pick the one with the smallest distance to the food (|dx| + |dy|, measured with wrap-around when walls are off); on a tie, the first in that order. If none is safe, `next` doesn't change.
- `danger_ahead` is true when the tile in direction `next` is one `turn_safe` would skip.

### 10.4 Random and food
- Random numbers come from **xorshift32** only: `x ^= x << 13; x ^= x >>> 17; x ^= x << 5` on an unsigned 32-bit `x`, and a number below n is `x % n`.
- To place food: list the free tiles (not snake, not obstacle) row by row (y 0→9, x 0→11 inside a row), draw one random number r, and use tile `r % count`. If there are no free tiles, there is no food (the safety step tries again next step).

### 10.5 Timing: steps are counted in screen refreshes
The device starts a step every **R screen refreshes**, where `R = round(refreshHz / speed)`, instead of using a millisecond timer.
Then every step lasts exactly the same time, and nothing judders. With a millisecond timer, a speed that doesn't divide the refresh rate (6 steps/sec at 39 Hz = 6.5 refreshes) alternates between 6 and 7 refreshes, a visible stutter (measured in the virtual device: 12.8 ms jitter, 0 ms when locked).
At 39 Hz the real speeds are: 2→1.9 · 3→3.0 · 4→3.9 · 5→4.9 · 6→5.6 · 7→6.5 · 8→7.8 steps/sec. The platform preview uses the same R, so the game feels the same on both. Timing never affects the game logic or the fingerprint.

### 10.6 Numbers and limits
score 0–999 · length 2–40 · growPending 0–40 · speed 2–8 · every number is clamped, never wrapped.
Growth stops at length 40: when the snake is 40 long, the tail moves as usual and `growPending` becomes 0.
`score_at` / `length_at`: a rule fires only once, the first step its value is >= N **and** its condition (if any) is true.

### 10.7 Fingerprint (for golden tests)
After each step, the state is hashed with **FNV-1a 32-bit** (start 2166136261, prime 16777619) over these integers, each fed as 4 bytes little-endian, in this order:
`step, score, length, dir, next, growPending, rng, over, won, food.x, food.y`, then each snake tile `x, y` from head to tail.
(dir/next: up 0, right 1, down 2, left 3. Booleans 0/1. No food = 255, 255.)
The same file + seed + input list must give the same fingerprint in JS and C++ at every step.
