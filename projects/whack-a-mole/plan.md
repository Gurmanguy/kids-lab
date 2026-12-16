# Whack-a-Mole (תפוס את החפרפרת): plan

**Status:** **built** in `platform/index.html`. **This is the original plan, kept as a record.** What is in the system today: the missions in `QA-log.md`, the rules in `contracts/whack-rules.md`. The main changes since the plan: mission 1 is design only (no play first, no hammer choice); mission 4 has no win rule (it arrives in mission 8); on the device the 12 holes fill the whole screen (200 × 146 px each), with the score and clock in the top bar.
**Place in the course:** decision D2 makes it the **first project**, the easiest. So it teaches the first ideas (events, score, time, chance) with as few pieces as possible, and it uses the screen's **touch**: you hit a mole by tapping it.

## 1. The game
- A board of **holes**: **4 × 3** (12 holes). Each hole is 150 px on the device, so it's easy to hit (the limit is 75 px).
- A mole pops up in a random hole, stays a short time, then hides. Tap it before it hides.
- A round has a **timer** (30 seconds), a **score**, and later **lives** and special moles.
- Same platform as Snake: missions, goals, the guess question, Biti, the code view, arenas, send to the screen, QA.

## 2. The step (fixed phases, like Snake)
| # | Phase | Hebrew | What runs |
|---|---|---|---|
| 1 | Tap | כשנוגעים בחור | Rules for a tap: on a mole, on an empty hole, on a special mole |
| 2 | Moles | החפרפרות | Built in: a mole pops up / hides by the clock; then rules for "a mole popped up" and "a mole got away" |
| 3 | Time | הזמן | Rules every N seconds, and when the time is up |
| 4 | Checks | בדיקות | Score, lives (win, faster, message) |

## 3. Rule pieces
**WHEN**
| Id | Hebrew | Meaning |
|---|---|---|
| `tap_mole` | כשנוגעים בחפרפרת | The kid tapped a hole with a mole |
| `tap_empty` | כשנוגעים בחור ריק | The kid tapped an empty hole |
| `mole_up` | כשחפרפרת קופצת | A mole just popped up |
| `mole_away` | כשחפרפרת בורחת | A mole hid before it was hit |
| `tap_gold` / `tap_bomb` | כשנוגעים בחפרפרת זהב / בפצצה | Special moles (mission 6) |
| `every_n` | כל N שניות | N = 5, 10 |
| `time_up` | כשהזמן נגמר | The round's time ran out |
| `score_at` | כשהנקודות מגיעות ל-N | Reused from Snake |
| `lives_at` | כשהלבבות מגיעים ל-0 | Lives ran out |

**DO**
| Id | Hebrew |
|---|---|
| `mole_hide` | החפרפרת נעלמת |
| `mole_new` | חפרפרת חדשה (in a random hole) |
| `score_add` / `score_sub` | נקודות +N / −N (reused) |
| `life_sub` | לב −1 |
| `time_add` | זמן +5 |
| `faster` | חפרפרות מהירות יותר (they stay up for less time) |
| `message` | הודעה (the kid types it, reused) |
| `game_over` / `win` | Reused |

About 10 pieces per mission at most, and every one has its own icon in the design system's grammar.

## 4. Missions (8)
| # | Mission | The kid builds | Idea | Goals |
|---|---|---|---|---|
| 1 | המשחק שלי | Name, arena, mole character, hammer | Settings | 4 choices |
| 2 | בום! | `tap_mole` → `mole_hide` | Event | Hit a mole, it hides |
| 3 | נקודות | + `score_add`, `mole_new` | Variable (score) | 5 points |
| 4 | נגד השעון | `time_up` → `win` if points ≥ 10, else `game_over` | Time, end of game | Win a 30-second round |
| 5 | פספוסים | `tap_empty` → points −1; `mole_away` → life −1; lives 0 → game over | Variables (lives), cost | Lose a life; win with lives left |
| 6 | חפרפרות מיוחדות | Gold → +5, bomb → life −1 | Kinds of things (if/else by kind) | Hit a gold one; avoid a bomb |
| 7 | יותר מהר | `every_n` 10 → `faster`; `score_at` 20 → message | Loop over time, difficulty | Survive the fast part |
| 8 | הרמה שלי | Design your own round: time, speed, how many bombs, a goal | Make (Use–Modify–Create) | A friend plays it |

Every mission continues from the last one, and the kid builds every new part himself, with no ready answers. The goals never ask for a move the game refuses.

## 5. Screens
- **Platform:** the same 3 columns. The device shows the hole board; the kid clicks holes with the mouse.
- **Device (800×480):** the board on the left 60% and a big timer and score on the right 40%. No D-pad: the board is touched directly.
- **Arenas (4):** a garden, a beach, a ship deck and space, with holes drawn in each style (the same idea as the Snake arenas).
- **Feedback:** a "בום!" flash and stars on a hit, a puff of dust on a miss, the hit counted in game memory.

## 6. QA
All the general checks in `docs/QA.md` apply as they are. Two new ones, written generally so later games get them too:
- **Fair chance:** with random moles, every hole gets a mole over a round, and no hole is picked much more than the others.
- **Touch targets:** every tappable thing on the device is at least 75 px. Today that holds for Snake's D-pad and now for the holes.

A QA "player" for touch games: it taps the first mole it sees, after a set reaction time (a careful player 0.6 s, a slow player 1.2 s), so goals are checked for slow kids too.

## 7. What's needed before building
1. `contracts/whack-rules.md` (like `snake-rules.md`): the exact step, timings, random and the game file fields.
2. New icons for the pieces above (mole, hammer, gold, bomb, life, time).
3. The engine and the 8 missions in `platform/index.html`, with Snake and Whack-a-Mole as two projects on the rail and the welcome screen.

## Questions (my recommendation first)
1. **4 × 3 holes** (recommended: big targets for 8-year-olds), or 3 × 3?
2. **Lives:** in mission 5 (recommended), or only time?
3. **Mission 1 as "play first":** the kid plays a complete game, predicts and then rebuilds it from empty (Use → Modify → Create). Recommended for the very first project, since the research says not to show 8–9-year-olds an empty table first. It's an exception to "no ready answers", because nothing is handed out in a mission he then has to build.
4. **Arenas:** garden, beach, ship deck, space (recommended), or the Snake arenas reused?
