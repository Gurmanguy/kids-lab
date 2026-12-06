# Whack-a-Mole QA log

System: `platform/index.html` (project "תפוס את החפרפרת", `#w=N` opens mission N). Standard: `docs/QA.md`.

## Latest run
**Automatic: PASS, 1596 of 1596 checks for the whole platform** (Snake and Whack-a-Mole together, `#selftest`).
Every general check runs on Whack-a-Mole too: content (C1–C16), building (B1–B10), screen (P1–P9), Biti (T1–T2), sending (S1–S2), plus the new TT1 (touch targets) and FC1 (fair chance).

## The 8 missions
| # | Mission | The kid builds | Idea | Goals |
|---|---|---|---|---|
| 1 | המשחק שלי | Plays a ready game (rules shown read-only); name, arena, character | Use: play and read | Name, arena, character, a full round |
| 2 | בום! | Tap mole → mole hides | Event | Hit one, 3 hits |
| 3 | נקודות | + points +1 | Variable (score) | 1 point, 5 points |
| 4 | נגד השעון | Time up → game over; points 10 → win | Timer, end | Time ends the game, win at 10 |
| 5 | פספוסים | Empty hole → −1; mole gets away → life −1; lives 0 → game over | Variable (lives), cost | Each of the three works |
| 6 | חפרפרות מיוחדות | Gold → hide, +5; bomb → hide, life −1 | Kinds | Gold = 5, bomb = life |
| 7 | יותר מהר | Every 10 s → faster; win at 15 | A time loop, difficulty | Faster, win at 15 |
| 8 | הרמה שלי | A rule of his own; send to the screen | Make | His rule ran, a win, sent |

## Issues found and fixed while building it
| Check | Issue | Fix |
|---|---|---|
| P1 | **Hole 0 (top left) could not be tapped**: the page read "hole 0" as "no tap" | New check: taps on holes 0, 5 and 11 all reach the game (failed on hole 0 first). Fixed in the step |
| C2 | "Win at 15" never ticked: a gold mole (+5) jumps the score past 15 | Goals check which "points reach N" rule gave the win, not the exact score |
| C11 / C10 | Mission 8's example own rule ("every 5 s → +5 s") sometimes never ran before the win | Example changed to "mole pops up → message"; Biti nudges when a game ends before the kid's own rule ran |
| P5 | Switching projects drew one project's game on the other's board | Each switch starts a fresh game of the new project |
| U1 | Mission 1's ready rules were folded away | A ready game to read is shown open |

## Freezes
| Tag | Checks | Notes |
|---|---|---|
| `whack-freeze-1` | 1596 / 1596 (whole platform) | Whack-a-Mole: 8 missions, 4 arenas, 3 characters, special moles, send to the screen |
