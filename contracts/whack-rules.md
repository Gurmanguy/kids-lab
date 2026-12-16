# Whack-a-Mole rules

What the platform sends and what the device runs for **תפוס את החפרפרת**. Same idea as `snake-rules.md`: a fixed template on the device, the kid's rules as data. The reference engine is `whEngineStep` in `platform/index.html`; the C++ player must behave the same for the same file, seed and taps.

## 1. The board and the clock
- **4 × 3 holes**, numbered 0–11 left to right, top to bottom. On the device each hole's touch area is 200 × 146 px (touch targets ≥ 75 px).
- **A step is 0.1 s.** A mole stays out `upSteps` steps, set by the **class level** (`design.level`, chosen by the teacher, never by the kid): easy 13 (1.3 s), **medium 10 (1.0 s, default)**, hard 8 (0.8 s). Each mole is fast (×0.8), medium or slow (×1.25). Rising and sinking take about 0.15 s.
- A new mole pops every `gap` + random(0–3) steps; `gap` starts at 5 (every 0.5–0.8 s, often 2–3 out at once). `faster`: a mole stays 0.15 s less, never below the level's floor (easy 1.2 s, medium 0.8 s, hard 0.7 s; the fastest mole is always hittable), and `gap` −1 (≥ 3).
- A round lasts the seconds in the kid's rule **"הזמן נגמר אחרי N שניות"** (N = 20, 30, 45, 60; clicked, never typed; 30 if there is no rule). `time_add` adds 5 s. **3 lives** when the mission uses lives. (`design.time` and `design.lives` in the file are always 30 and 3, and the device doesn't read them.)
- Special moles (from mission 6): each pop is gold 20%, bomb 20%, mole 60%. Bombs that hide by themselves cost nothing.
- **Peekers** (from mission 1): 25% of pops are a figure that comes only half out and goes back down. Three speeds: slow (10 steps), medium (6), fast (3). A tap on a peeker is a miss (`tap_empty`); a peeker never "gets away".
- **Double peekers** (from mission 7): 30% of real moles peek, hide, peek, hide, then come out. They can be hit only when out.
- Every pop comes from the seed (xorshift32), so the same seed and taps always give the same round.
- This engine is the one exception to "whole numbers only": the time out is kept in half steps and rounded the same way on both sides. New games use whole numbers.

## 2. The step: fixed phases
| # | Phase | Hebrew | What runs |
|---|---|---|---|
| 1 | Tap | כשנוגעים בחור | The tap of this step (if any): `tap_mole` / `tap_gold` / `tap_bomb` on a mole of that kind, `tap_empty` on an empty hole |
| 2 | Moles | החפרפרות | Built in: moles age and hide (`mole_away` for each that got away), a new mole may pop (`mole_up`) |
| 3 | Time | הזמן | The clock goes down; `every_n` every N seconds; `time_up` when it reaches 0 |
| 4 | Checks | בדיקות | `score_at` when the score first reaches N; `lives_at` when lives first reach 0 |

Inside a phase, rules run top to bottom. "The mole" in an action is the one the event was about (the tapped one, the one that popped, the one that got away).

## 3. WHEN (triggers)
| ID | Hebrew | Phase |
|---|---|---|
| `tap_mole`, `tap_empty`, `tap_gold`, `tap_bomb` | נוגעים בחפרפרת / בחור ריק / בזהב / בפצצה | 1 |
| `mole_up`, `mole_away` | חפרפרת קופצת / בורחת | 2 |
| `every_n` (N = 5, 10 s), `time_up` (N = 20, 30, 45, 60 s) | כל N שניות / הזמן נגמר אחרי N שניות | 3 |
| `score_at` (N = 5, 10, 15, 20), `lives_at` | נקודות מגיעות ל-N / הלבבות נגמרים | 4 |

## 4. DO (actions)
| ID | Hebrew | What it does | In the file |
|---|---|---|---|
| `mole_hide` | החפרפרת נעלמת | Hides "the mole" | `["mole_hide"]` |
| `mole_new` | חפרפרת חדשה | Pops a mole in a random free hole now | `["mole_new"]` |
| `score_add` | נקודות +1 / +5 | Adds points (0–999) | `["score_add",1]` or `["score_add",5]` |
| `score_sub` | נקודות −1 | Never below 0 | `["score_sub",1]` |
| `life_sub` | לב −1 | Never below 0 | `["life_sub",1]` |
| `time_add` | זמן +5 | Adds 5 seconds | `["time_add",5]` |
| `faster` | חפרפרות מהירות יותר | Moles stay 0.15 s less (down to the level's floor) and pop more often | `["faster"]` |
| `message`, `game_over`, `win` | as in Snake | | |

## 5. The game file
As `game-format.md`, with `"template": "whack"` and `design: { arena, character, level, holes:[4,3], time:30, lives:3, play }` (`play`: see `game-format.md`). Arenas: `garden`, `beach`, `ship`, `space`. Characters: `mole`, `robot`, `alien`. Rules ≤ 24, 1–3 actions each.

## 6. Missions
See `projects/whack-a-mole/plan.md` (8 missions) and the reference flows in `platform/index.html`. Mission 1 is **design only** (name, arena, character, shown on the screen); playing opens up from mission 2.
