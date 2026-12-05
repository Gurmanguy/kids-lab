# Snake · Rule menu (Block Book v0.1, draft for review)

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
| `title` | שם המשחק | Text, up to 20 characters | "הנחש שלי" |
| `snakeColor` | צבע הנחש | Palette colors: cyan, mint, purple, orange, pink, yellow | cyan |
| `food` | האוכל | apple, cherry, diamond, coin, heart (star is the score symbol) | apple |
| `shape` | צורת הנחש | round, square, pixel | round |
| `speed` | מהירות | 2–8 steps per second | 4 |
| `startLength` | אורך התחלה | 2–5 | 3 |
| `walls` | קירות | on (hitting a wall ends the game) / off (the snake comes out the other side) | off |
| `controls` | שליטה | D-pad + swipe (both always work) | — |
| `obstacles` | המכשולים שלי | Tiles the kid paints on the board (see §2.1) | none |

### 2.1 Obstacles: the kid builds the map
In the design section, the kid opens a small board editor and taps tiles to place or remove **obstacles**. They are drawn as walls (brick symbol, gray, from the symbol dictionary).
- Up to **20** obstacle tiles. This keeps the device within its limit of 64 things on the board: snake up to 40, food 1, obstacles 20.
- The snake's start row and the 2 tiles in front of its head stay clear: the editor won't let the kid paint there, so the game can always start.
- Food is never placed on an obstacle.
- Touching an obstacle fires `touch_obstacle`. Like the body, **nothing happens unless the kid adds a rule** (for example "כשהראש נוגע במכשול → סוף המשחק" or "→ נקודות −1").
- Ready-made shapes to start from: empty, a box in the middle, two lines, a maze corner. The kid can change them tile by tile.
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
| `danger_ahead` | אם יש סכנה לפניי | 2 | The next tile is a wall (when walls are on) or the body |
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
- **Walls on, but no `touch_wall` rule** → hitting a wall still ends the game (the template's default).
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
  "formatVersion": 1,
  "template": "snake",
  "design": { "title": "הנחש המהיר", "snakeColor": "cyan", "food": "apple", "shape": "round", "speed": 4, "startLength": 3, "walls": true,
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

## 9. How the current course maps to this
| Current level | Becomes |
|---|---|
| 1 Design | Design settings (§2), including building the obstacle map (§2.1) |
| 2–6 "Building the engine" (x, y, lists, edges) | **Kept, as platform-only lessons** about how a game engine works inside (decided). They don't produce a game for the device. Their main loop uses **fixed, labeled slots** (see below), so the kid never has to work out the order |
| 7–8 "Teaching the snake" (brain) | Brain rules (phase 2): `food_dir_*`, `danger_ahead`, `turn_*`, `turn_safe`. These are plain rules, not AI |
| 9 "AI design" | Removed from the POC (D1) |

## Questions for you
1. ~~Touching the body~~: only when the kid adds the rule *(decided)*
2. ~~Arrows~~: the kid builds the controls, as today *(decided)*
3. ~~Engine levels~~: kept as platform-only lessons *(decided)*
4. **Order of actions (decided):** order inside a loop is too hard to leave to the kid.
   - In the games, the fixed phases (§3) handle it.
   - In the engine levels, the main loop becomes **fixed, numbered slots** that are already in the right order, each with a short title:
     1. זזים (move)
     2. מוסיפים ראש לגוף (add the head)
     3. אוכלים (eat)
     4. מקצרים את הזנב (trim the tail)
     5. קירות (walls)
   - The kid fills each slot with actions and conditions. The slots can't be moved, so the math and code thinking stays and the ordering trap goes.
   - No separate "order" level.
