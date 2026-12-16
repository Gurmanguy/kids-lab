# Snake QA log

System design (working): `platform/index.html`. Standard: `docs/QA.md`.

## Latest run
**Dec 16, 2026: PASS, 2653 of 2653 checks (whole platform, 3 games).** Snake now has **8 missions**: mission 9 was removed on Dec 15, and mission 8 ends with sending the game to the screen.

Earlier run, with 9 missions: PASS, 2126 of 2126 checks (every content check × 4 arenas + a painted map) (`platform/index.html#selftest`, headless Edge).
Covers C1–C3, C5, C6, C8–C14, B1–B4, B6–B8, P1, P2, P5, P6 for all 9 missions, including playing every reference solution through the real page and checking that the goals tick and the rail marks the mission done.

## The missions (flow summary)
| # | Mission | Kid builds | Concept | Goals |
|---|---|---|---|---|
| 1 | המשחק שלי | Name, arena (4), snake color, food; can paint obstacles (up to 20) | Settings | 4 design choices |
| 2 | ראש שזז | Rules ↑ and → (from empty) | Event (when → then) | Turn up, go back right |
| 3 | כיוון וחצים | Rules ↓ and ← | No U-turn into yourself | Left, all 4 directions |
| 4 | אוכלים | Touch food → points +1, new food; points 5 → win | Comparing positions | 1 point, food jumps, win at 5 |
| 5 | גדלים ונפסלים | Body grows; touch body → game over | Variable (length), an end | Grows; ▶ tested "body ends the game" |
| 6 | מכשולים | Touch obstacle → game over **or** points −1 (obstacles glow while building) | A list of places | ▶ tested "obstacle does something" |
| 7 | הנחש מקבל מוח | Food-direction rules (autoplay) | A brain made of rules | Eats alone, 3 alone |
| 8 | נחש זהיר | Danger → turn safe, last in the brain (▲▼ to check); win rule 15 | Order: the last rule decides | 15 points without crashing; sent to the screen |
| ~~9~~ removed | הנחש לומד ממך | Plays to collect examples, trains, lets it play (written brain switched off) | Machine learning from examples | 12 examples, trained, 3 points with the learned brain |

Each mission has: intro, predict (except 1), hint, concept, nudges for known mistakes, win line, next button (Biti covers every step).

## Issues found and fixed in this run
| Check | Issue | Fix |
|---|---|---|
| C3 | Mission 8 said "without a safety rule the snake crashes", but with win at 10 it won first (it crashes at 10 points) | Win moved to 20: the starter crashes at 10, the solution reaches 30+ |
| C2 | Mission 6 win run could crash before 10 points | QA now plays the win run like a careful kid; content unchanged |
| C1 | Mission 9 counted as "already solved" (its starter = its solution, the work is collecting and training) | Starter play for 9 = no examples, no training |
| P4 | "Apple cut" in the touch-food icon (stroke went past the 24px box) | Icons may draw past their box (`overflow: visible`) |
| P3 | Every rule was 2 lines high because of the empty "+ פעולה" slot | The slot shows only when the rule is empty or while dragging an action |
| C6 | "+1" showed as "1+" in Hebrew labels | Direction mark before "+1" |
| — | "גדל ב-1" unclear (user) | Now "הגוף גדל ב-1" / "הגוף קטן ב-1" |
| — | Message text fixed (user) | The kid types the message inside the rule; the game and the code view use it |
| C9 | Mission 1: picking the apple (or the first color) unticked the goal, because the goal checked "not the default" | Goals now check that the kid made a choice; QA tries every color, every food, several names and message texts |
| C9 | Keeping the current name or color did not count | Leaving the name box (or Enter) counts; clicking the current color/food counts |
| C10 | "Win at 10" and "5 points → faster" ticked with any number (e.g. win at 20) | Goals that name a number now check that number; QA tries every value of every number in all 9 missions |
| C11 | Mission 2: after turning up, ↓ was a U-turn and was ignored, so the kid could not finish without restarting. QA missed it because its play restarted the game between goals | New check: the reference play may not restart a running game, and from 40 random moments the goals must still be reachable in the same game (it failed 40/40 before the fix). Fix: mission 2 starts with one example rule (→), the kid builds ↑ and ↓; mission 3 adds ←; a nudge explains the U-turn |
| C12 | Mission 2 started with a ready "→" rule: a free answer, not challenging | New check C12 (start = only earlier missions' work; failed on freeze-1). Mission 2 starts empty |
| C13 | Mission 2 still felt broken: after turning up, ↓ was refused (no reverse) | New check C13 (after any press-goal, the other press-goals work at once; failed on freeze-1). Mission 2 goals: up, then back right (kid builds ↑ and →); mission 3: kid builds ↓ and ← |
| B9 | Rules from earlier missions were folded away, and the code view left out phases the mission did not use: late missions looked almost empty | Every rule and its phase are always shown (inactive arrows in autoplay say so); the code view has all of them. New checks B9 (all rules on screen) and B6 (all rules in the code) |
| C14 | Moving to mission 3 did not show the finished mission 2: each mission kept its own copy, saved the first time it was opened (a peek ahead froze an empty copy), and the browser kept old saves | New check C14 (failed in all missions 2→9 first). Fix: one program per session that every mission shows and adds to; skipped missions are filled in for that view only; nothing saved between page loads |
| P3 | The message tile stuck out of its rule box (missions 6–9) | New automatic check P3 (failed on the old layout first); the THEN box now grows to fit |
| C14 | A skipped mission 5 brought back its message as "כל הכבוד!" instead of "יותר מהר!" | The text is part of the rule in the reference answer |
| A1/C2 | With arenas, missions 7 and 9 couldn't be finished in the desert and space: the first food was always at (8,2), right behind a pillar, and every game had the same seed | First food and each game come from their own seed; goals that add up may take several games (restart only after a game ended) |
| C16 | On a dense painted map the self-playing snake could circle forever (mission 8) | New check C16 (failed on the old safe-turn first). `turn_safe` sometimes takes another safe way |
| R2 | Race to 20: even with the right brain the kid won only 8–12 of 20 games (the long snake gets trapped) | Race to 15: 14–18 of 20; Biti's order (safety rule first) wins 0. Check R2 keeps it so |
| C10 | With the win rule at 20 the kid "won" a race to 15 | The race ends at exactly 15; a nudge says to set the win rule to 15 |
| T1 | Biti said "the row where the snake starts must stay clear", but the jungle had a tree on that row (only x 0–6 was kept clear) | New checks T1 (Biti's sentences vs. the real rules; failed first) and T2 (numbers in texts are real). The whole start row is clear in every arena, in painting and in the screen's file check |
| C17 | Missions 5 and 6 asked to crash and also to win (two games, one lost on purpose) | New check C17. The win moved to mission 4; 5 and 6 each fit one game |
| P5 | Home and prompt buttons did nothing; reset only reset rules | Home screen with both projects (prompt is locked until Snake is done); "start the mission again" resets rules, game, goals, guess and Biti |

## Still needs a person (manual checks)
- C4 Hint leads to the solution, C7 concept is correct: read each mission once while playing.
- P3/P4 at 1280px width and in dark mode (not built yet).

## Decided
Missions 2–6 are taught with rules, and mission 9 was "the snake learns from you" (removed on Dec 15; `contracts/snake-rules.md` §9 and `docs/00-ACTIONS.md` updated).

## Freezes
| Tag | Checks | Notes |
|---|---|---|
| `snake-mockup-freeze-1` | 320 / 320 | First freeze. From here: bug fixes only, each with a general check first (QA.md §7) |
| `snake-mockup-freeze-2` | 330 / 330 | Mission 2 content fixed; C12 no ready answers, C13 no refused move between goals |
| `snake-freeze-3` | 1141 / 1141 | Arenas + painting, obstacles mission, race against Biti, send to the screen |
| `snake-freeze-4` | 1139 / 1139 | Race removed (not clear enough) → feature plan `projects/snake/features/race-against-biti.md`; mission 8 back to "נחש זהיר" with ▲▼ order and check O1 |
| `snake-freeze-5` | 1153 / 1153 | Start row fully clear; T1 Biti tells the truth, T2 numbers are real |

Shared platform update (`whack-freeze-7`, 2192/2192): clear mission finish with green check animations and a next button on the goal card (CM1, CM2) applies to Snake too.

Shared platform update (`platform-freeze-1`, 2201/2201): the page opens on a games menu; picking Snake plays a 4-second intro of a snake eating dots (MN1-MN3).
