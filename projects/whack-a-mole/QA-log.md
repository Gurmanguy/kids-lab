# Whack-a-Mole QA log

System: `platform/index.html` (project "תפוס את החפרפרת", `#w=N` opens mission N). Standard: `docs/QA.md`.

## Latest run
**Dec 16, 2026: PASS, 2653 of 2653 checks (whole platform, 3 games).**

Earlier run: PASS, 2124 of 2124 checks for the whole platform (at 1366 × 900) (Snake and Whack-a-Mole together, `#selftest`).
Every general check runs on Whack-a-Mole too: content (C1–C16), building (B1–B10), screen (P1–P9), Biti (T1–T2), sending (S1–S2), plus the new TT1 (touch targets) and FC1 (fair chance).

## The 8 missions
| # | Mission | The kid builds | Idea | Goals |
|---|---|---|---|---|
| 1 | המשחק שלי | Name, arena, character (design only, shown on the screen) | Settings | Name, arena, character |
| 2 | בום! | Tap mole → mole hides | Event | Hit one, 3 hits |
| 3 | נקודות | + points +1 | Variable (score) | 1 point, 5 points |
| 4 | נגד השעון | Time is up after N s (clicked: 20–60) → game over | Timer, end | Time ends the game, 10 points before it does |
| 5 | פספוסים (peekers appear) | Empty hole → −1; mole gets away → life −1; lives 0 → game over | Variable (lives), cost | Each of the three works |
| 6 | חפרפרות מיוחדות | Gold → hide, +5; bomb → hide, life −1 | Kinds | Caught gold (+5); ▶ tested the bomb |
| 7 | יותר מהר | Every 10 s → faster (double peekers appear) | A time loop, difficulty | Faster; survived to the end |
| 8 | הרמה שלי | A rule of his own (e.g. points 20 → win); send to the screen | Make | His rule ran, a win, sent |

## Issues found and fixed while building it
| Check | Issue | Fix |
|---|---|---|
| P1 | **Hole 0 (top left) could not be tapped**: the page read "hole 0" as "no tap" | New check: taps on holes 0, 5 and 11 all reach the game (failed on hole 0 first). Fixed in the step |
| C17 | Mission 4 (user): "time ends the game" could not be done once you won (winning ends the game first) | New check C17: all goals in one game (failed on Whack 4–5 and Snake 5–6 first). Whack 4 = the clock ends the game + 10 points before it; the win moves to mission 7. Snake: the win moves to mission 4, 5 = grow + game over, 6 = the obstacle rule |
| — | Animation too simple (user) | Smooth motion between steps (60 frames/s): rise and sink, hammer, squash, stars, floating points, dust, bomb flash and shake, blinking, gold sparkle. New figures: peekers in 3 speeds (from mission 5) and double peekers (from 7). Round length is a clicked number (20–60 s). Checks TM1, PK1–4, AN1–2 |
| — | Too easy (user): a mole stayed out 1.4 s and came every 0.9–1.2 s | Medium: out 0.9 s, a new one every 0.5–0.8 s, rise 0.15 s; faster −0.15 s (≥ 0.45). Class levels easy 1.2 s / medium 0.9 / hard 0.7 (`?tier=`), and every content check runs at every level |
| QA | A comment in the middle of a code line hid the rest of the line and the page didn't load (second time) | QA now checks the page's syntax first and fails with the line |
| P3 | QA's layout check depended on the test window's remembered size | QA always runs at 1366 × 900 |
| D1/U2 | The design mission played a ready game (user: "functionality opens up as you go") | Mission 1 is design only; game memory and the score appear from the mission that introduces them. Checks D1, U2 |
| — | A bit too fast (user) | +0.1 s at every level: easy 1.3, medium 1.0, hard 0.8 s (floors 1.2 / 0.8 / 0.7) |
| G2 | Goals asked the kid to fail (user): "lose a life", "lives run out", "bomb costs a life" | New check G2 (failed on Whack 5–7 and Snake 5–6 first). Goals are positive; punishing rules are proved with **▶ בדוק** tests (checks GT1–GT2) |
| FA1 | Mission 7: after speed-ups the fastest moles left before a kid could react, so nobody could survive (easy and hard) | New check FA1; each level has a hittable floor |
| IC1 | "כל 10 שניות" had no icon (user) | Icon added; check IC1 for every piece |
| — | Peekers and mole speeds only in later missions (user) | Peekers from mission 1; moles fast/medium/slow everywhere |
| P10 | **Clicking moles failed most of the time** (user): the board redraws 10 times a second, and a click needs the button to go down and up on the same drawing | New check P10 (failed first). Taps count on button-down (pointerdown), no scrolling on touch |
| P11 | A "—" next to the clock in missions 2–3 looked like the game was stuck (user) | New check P11. The clock and lives show only from the mission that adds them |
| QA | The QA's own page play also dropped taps on hole 0 (`if(inp)`) | Fixed; same kind of bug as the hole-0 tap |
| C2 | "Win at 15" never ticked: a gold mole (+5) jumps the score past 15 | Goals check which "points reach N" rule gave the win, not the exact score |
| C11 / C10 | Mission 8's example own rule ("every 5 s → +5 s") sometimes never ran before the win | Example changed to "mole pops up → message"; Biti nudges when a game ends before the kid's own rule ran |
| P5 | Switching projects drew one project's game on the other's board | Each switch starts a fresh game of the new project |
| U1 | Mission 1's ready rules were folded away | A ready game to read is shown open |

## Freezes
| Tag | Checks | Notes |
|---|---|---|
| `whack-freeze-1` | 1596 / 1596 (whole platform) | Whack-a-Mole: 8 missions, 4 arenas, 3 characters, special moles, send to the screen |
| `whack-freeze-2` | 1620 / 1620 | Taps on button-down (P10), no placeholder dash (P11) |
| `whack-freeze-3` | 1711 / 1711 | One game per mission (C17), round length setting, smooth animation, peekers (3 speeds) and double peekers |
| `whack-freeze-4` | 2039 / 2039 | Faster moles, class levels, every check at every level |
| `whack-freeze-5` | 2126 / 2126 | Positive goals with ▶ tests, fair speed floors, peekers and mole speeds from the start |
| `whack-freeze-6` | 2124 / 2124 | Design-only mission 1, things open up as you go, +0.1 s per level |
| `whack-freeze-7` | 2192 / 2192 | Clear mission finish: green check animations, "המשימה הושלמה!" card with confetti and a next button (CM1, CM2) |
| `platform-freeze-1` | 2201 / 2201 | Games menu at the start, a 4-second intro per game (snake eating dots, hammer whacking moles), QA MN1-MN3 |
