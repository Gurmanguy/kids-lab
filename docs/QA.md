# QA standard for Kids Lab content

**Every check here is general: it must work for every project and mission we will make (Snake, Whack-a-Mole, Flappy, and later ones), never a special case for one mission.** A project joins the QA by giving its missions (goals, starter, reference answer, play policies) and its engine; the checks run on that data.

Every mission (level) in every project passes this before a kid sees it. Snake is the first project to go through it.

A mission is **ready** only when every check below passes. The automatic checks run in the browser (`#selftest`, see §5); the manual checks are done by a person playing the mission.

## 1. The content flow (every mission has all of these)

| # | Step | What the kid sees | Biti's part |
|---|---|---|---|
| 1 | **Open** | The mission card (goal list), the build area with the starter rules, only the actions this mission needs | **Intro**: one line, what is wrong or missing ("the snake eats but doesn't grow") |
| 2 | **Predict** | One question with 2 answers, about the *starter* code (PRIMM "predict") | Asks it; Run is locked until the kid answers |
| 3 | **Run the starter** | The game runs the starter code | **Right / wrong guess** line, based on what the engine really did |
| 4 | **Build** | Drag actions, change numbers, remove, reorder by phase | **Hint** (button): the exact next move. **Concept** (button): the idea in 1–3 short lines |
| 5 | **Run again** | The yellow outline shows which rule fired; game memory shows the changes | **Nudge**: when the engine sees a known mistake (ate but didn't grow), Biti says what to try |
| 6 | **Goal** | Each goal ticks by itself when the engine sees it happen | **Win** line: names what the kid built, then "next mission" |

Rules for the flow:
- Biti speaks in **one** place (his bubble), one line at a time, addressing a boy, Hebrew only.
- The same word is used in the mission, Biti, the goal and the action label.
- A goal is checked from what the **engine** did, never from which blocks are present.
- Every mission can be finished with **only** the actions in its panel.

## 2. Content checks (is it legit?)

| Check | Pass when |
|---|---|
| C1 Starter is not already solved | Running the starter (with the mission's play policy) does **not** reach all goals |
| C2 Solution exists | The reference solution, built only from the panel's actions, reaches **all** goals |
| C3 Predict is true | The answer marked right is what the engine actually does with the starter |
| C4 Hint leads to the solution | Following the hint text literally gives the reference solution (or one that passes C2) |
| C5 Panel is complete and minimal | Every id in the panel exists in the rule menu; every action the solution uses is in the panel |
| C6 Words | Every kid-facing text is Hebrew, ≤ 90 characters (goals ≤ 30), no English words (x and y are allowed), no blame |
| C7 Concept is correct | The concept text matches what the engine really does (checked by a person) |
| C8 Biti covers the flow | Intro, predict, hint, concept, nudge(s), win all exist |
| C9 Every free choice can reach the goal | Each option the kid may pick (every color, every food including the default, any name, any message text) ticks its goal. A goal checks that the kid **made** a choice, never that he picked something other than the default. (A goal that names a value, like "win at 10", is not a free choice) |
| C10 Numbers in goals | Keeping the current value counts as a choice. A goal that names a number ("win at 10") ticks with that number only; for every other number in the mission, every value the kid can pick still reaches the goals. Tested for every number in every mission |
| C11 One continuous game, no dead ends | The kid can finish the mission in **one game**, without pressing restart while the game is still running (starting a new game after game over / win is fine). Tested by playing randomly for a while at 40 random moments and then checking the goals can still all be reached in the same game. A mission that can get stuck (e.g. only ↑ and ↓ exist, so after turning up the kid can never go down) fails |
| C12 No ready answers | A mission starts **only** with what the kid built in earlier missions. No example rule, no half-built rule of the new idea. The kid builds every new part |
| C13 No refused move between goals | For goals reached by a press (or tap, flap…): after reaching any one of them, pressing for any other one works right away. The game never refuses the obvious next step (e.g. goals "turn up" and "turn down" fail, because from up, down is refused) |
| C14 Continuity | What the kid built in a mission is exactly what the next mission starts with (his own rules, numbers and texts), even if he peeked at later missions before finishing. A page load always starts fresh (no saved state between visits) |
| C15 Choices never break later missions | When a mission lets the kid choose between answers (e.g. obstacle → game over **or** points −1), every choice keeps this mission and all later ones finishable |
| C16 Self-play never gets stuck | A game that plays by itself never runs 400 steps without progress while the game is still on (4 long games per mission) |
| C17 One game | All the goals of a mission can be reached in **one game** by some way of playing. Never "win, then lose on purpose in another game" (goals that end the game must not fight each other) |
| G2 Positive goals | Every goal is something the kid achieves. A kid who only plays to win (never fails on purpose) reaches every goal. A rule that punishes (game over, lose a life) is proved with a **▶ בדוק** test, never by asking the kid to fail |
| GT1–GT2 Tests | Every ▶ test fails before the rule is built and passes after; the goal shows the ▶ button, the scene plays on the screen and Biti says the result |
| T1 Biti tells the truth | Every fixed sentence Biti says about the rules (painting, sending) is checked against the real rule: if he says "the start row stays clear", no arena has an obstacle there and painting refuses the whole row; if he says "up to 12", the limit is 12 |
| T2 Numbers are real | Every number in a mission's texts (intro, hint, win, concept, nudges, guess question) is one of that mission's real numbers: a goal's number, a rule's number, or 1 |

## 3. Building checks (does every build option work?)

| Check | Pass when |
|---|---|
| B1 Drag an action into a rule | It lands at the end, in order; the 4th is refused (red outline) |
| B2 Drag a trigger onto its phase | A new rule appears in that phase only; other phases refuse it |
| B3 Remove | × removes one action or one rule; nothing else moves |
| B4 Numbers | Clicking a number (5, 10…) cycles through its allowed values, and the engine uses the new value |
| B5 Order | Rules in a phase run top to bottom; the code view shows the same order |
| B6 Code view | Programmer mode shows code that matches the rules exactly |
| B7 Reset | "Start the mission again" restores starter rules, game, goals, guess and Biti |
| B9 All work is reachable | Every rule the kid built, in this and earlier missions, is in the code view and can be seen on screen (minimized phases open with one click) |
| B10 Order | ▲▼ move a rule up or down inside its phase; the game and the code view follow the new order; the first can't go up, the last can't go down |
| F1 Focus | Phases the mission doesn't work on are minimized to one line (icons + count); the phases it works on are open |

## 4. Play and screen checks

| Check | Pass when |
|---|---|
| P1 Controls | Run/Stop, Step, Restart game, arrows (screen buttons and keyboard) all work |
| P2 Autoplay missions | Arrows are off, Biti says why |
| P3 Device screen | Board, axes, head guide lines and labels fit; nothing is cut; D-pad stays inside the frame | Automatic: every tile inside its rule box, every rule inside the build area
| P4 Icons | No icon is clipped at any size used (tile 22px, phase badge 18px, panel 24px) |
| P5 Navigation | Every rail mission opens its mission; the project and home buttons open their screens |
| P6 No errors | The browser console has no errors after clicking everything |
| A1 Arenas and maps | For every arena (and the fullest map a kid can paint): the start zone and first food are clear, every free cell can be reached, the obstacle count is within limits. **All content checks run once per arena and once on a painted map**, so a design choice in mission 1 can never break a later mission |
| P8 Painting | Painting adds and removes obstacles in the game; the start row, the food, closing off an area and going over the limit are refused; "back to the arena" and "clear" work |
| P9 Projects | Switching projects (rail buttons, landing tabs) opens the other project with its own screen, and each project keeps its own work |
| TT1 Touch targets | Every touchable thing on the device is at least 75 px (Snake's arrow buttons, Whack-a-Mole's holes) |
| FC1 Fair chance | When a game places things at random, every place gets its turn: over a long round every hole gets moles, none more than 3× another |
| P10 Taps while the game runs | A tap counts the moment the finger or mouse goes down, even if the board redraws before it comes up (games redraw 10 times a second; a "click" would often be lost) |
| P11 No placeholders | No "—" or empty value on the device or in game memory: a mission shows only what it uses (no clock before the mission that adds time) |
| D1 Design is design | A design mission only shows the screen with the kid's choices: no run, step, guess, game memory or sending |
| U2 Things open up as you go | Game memory and the score on the screen show only what the missions so far have introduced |
| CM1 Clear finish | A finished mission turns the goal card green with "המשימה הושלמה!" and a big next button on the card; the button opens the next mission (the welcome screen after the last); the rail dot pops |
| CM2 Green check | A goal that ticks during the mission gets the check animation (box pops, check draws, row flashes) |
| MN1 Games menu | The page opens on a menu with a card per game (art, progress); a card plays the game's intro and opens its landing; the landing's "כל המשחקים" goes back; the rail's other-game button also plays the intro |
| MN2 Every game has an intro | Each game in the platform has a 4-second intro (a click, Esc or reduced motion skips it) |
| MN3 Intros run | Each intro runs its full 4 s frame by frame at 1366×900 and 800×600 without errors, and its action really scores |
| GF1 Same game, same card | Sending a game again keeps its id (the device replaces its card); a new name makes a new id |
| GF2 Whack settings travel | The Whack-a-Mole file carries the mission's play settings (time, lives, peekers, gold and bombs, double peekers) |
| GF3 Hebrew as images | The game's name travels as a 1-bit image of the right size, and the file still passes the device's checks |
| CH1 How to steer | Snake missions where the kid steers show "שולטים בנחש עם החצים במקלדת, או בהחלקה על הלוח" under the screen; hidden in design, self-playing missions and Whack-a-Mole |
| SE1 Ends on the screen | Each project's last mission asks to send the game to the screen; the goal ticks only after the device says "saved" |
| TM1 Time settings | The round lasts exactly the seconds the kid picked (every value), and every "+5 seconds" adds exactly 5 |
| FA1 Fair speed | At every level, the fastest a figure can ever be (after all speed-ups) stays out longer than a kid of that level needs to react |
| IC1 Icons | Every trigger, action and phase has its icon |
| L1 Levels | When a game has class levels (easy / medium / hard), **every content check runs at every level**, with a QA kid whose reaction fits the level (1.0 s / 0.6 s / 0.4 s). Every mission must be finishable at every level |
| PK1–PK4 Fake-outs | A figure that only peeks can't be hit and never costs a life; a kid who waits for the whole figure is never fooled, an impulsive one is; every speed appears; a double peeker can be hit only when it's out |
| AN1–AN2 Motion | Figures move smoothly between game steps (not in jumps); a hit shows its animation (hammer, squash, points) |
| G1 Obstacle look | Grey before the mission that teaches them, glowing in it while building (never while the game plays) until the rule exists, normal after |
| S1 The game file | For every mission × arena: the file sent to the screen passes the device's own checks (contracts/game-format.md §3) and the same game always makes the same file. The checker itself refuses broken files (too many rules, unknown ids, empty rule, obstacle in the start zone, too big, wrong version) |
| S2 Sending | Connected: the file is sent with every rule and "got it" shows on the screen. Not connected: nothing is sent and Biti says why. A rule with no action is not sent and Biti says what to fix |
| O1 Order lessons | A mission that teaches order: the right order reaches the goal in most games (≥ 3 of 8 per arena) and more often than the wrong order |
| FA2 Fair flight | The jumping bird: at the slowest and the fastest pace, with the widest and the narrowest gap, a player who aims for each gap passes 40 pipes in 6 of 6 games without touching one |
| BN1 Missed bonus | A gold mole that gets away is only a missed bonus: it never fires "a mole runs away" (no heart lost) |
| MH1 Out of the hole | Every hole's figure is drawn into the hole's opening (it comes up out of it, not stuck on the rim) |
| ID1 Unique ids | No id is used twice on the page after the design mission, a game mission and the landing (a clip or gradient id used twice silently draws the wrong shape: moles slid in from under their holes) |
| P7 Goal card on mission change | "Next mission": the goal card shows big in the middle, tasks light up, then it returns. Jumping from the rail (or restarting): the card stays in place with a short yellow border |

## 5. How to run

- **Automatic** (in a 1366 × 900 window, the common school laptop): open the platform design (`platform/index.html`) with `#selftest` at the end of the address. The page plays every mission (starter and solution), checks C1–C3, C5, C6, C8–C14, B1–B4, B7, P1, P5, P6, and prints a report at the top. The command line version: `msedge --headless --dump-dom "file:///…/platform/index.html#selftest"`.
- **Manual**: play each mission as a kid would, following the hint; check C4, C7, P2–P4.
- A failing check is a bug in the content or the platform, never "the kid's fault".

## 6. Snake QA log

See `projects/snake/QA-log.md` for the latest run and the issues it found.

## 7. The bug rule (how we keep getting it right)
1. A bug found by a person means the QA had a hole.
2. **First** write a general check that catches that *kind* of bug in any mission, and see it **fail** on the current version.
3. Then fix the content or the code, and see the check pass.
4. Log it in the project's QA log: what the kid saw, the check added, the fix.

## 8. Code freeze
A freeze is a git tag on a version where the full QA passes. **Run the QA right before every commit and every tag;** a page that doesn't load (no report) counts as a failure. After a freeze, only bug fixes go in (each following §7) until we decide to open new work. Every freeze is listed in the project's QA log with its check count.

## Device tests (with the screen connected)
Run after any change to an engine, the game file or the USB protocol, on top of the platform QA:
1. `bash tools/parity_dump.sh parity.json`: the platform runs every mission's solution and records the taps and a state fingerprint every 25 steps.
2. `python tools/device_test.py parity.json COM3 1`: **D-PAR** each mission is sent over USB and run on the device with the same taps; every fingerprint must match.
3. `python tools/device_test.py parity.json COM3 20`: **D-USB** every mission is sent 20 times in a row with no failure.
