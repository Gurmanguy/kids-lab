# 07 · Partner brief: what we built, how to use it, and the next research task

## 1. What it is
**Kids Lab (סדנת הבונים)**: a Hebrew no-code platform where kids aged 8–12 build real games from rules (WHEN → DO), then send them with one click to a real handheld touch screen and play exactly what they built.
Every game is a project of missions: each mission teaches one coding idea (events, variables, conditions, loops, order, randomness, physics) and ends with a working game.

## 2. Where everything is
| What | Where |
|---|---|
| Home page | https://gurmanguy.github.io/kids-lab/ |
| The platform (Chrome or Edge only) | https://gurmanguy.github.io/kids-lab/platform/ |
| Update the screen's software | https://gurmanguy.github.io/kids-lab/flash/ |
| All the code and docs | GitHub: `Gurmanguy/kids-lab` (branch `main`). The site updates by itself a minute after each push |
| The demo script and backup plan | `docs/06-DEMO-KIT.md` |
| The quality checks | `docs/QA.md` |
| Game rules (each game's engine) | `contracts/` (`snake-rules.md`, `whack-rules.md`, `fly-rules.md`, `game-format.md`, `usb-protocol.md`) |

The platform is one file: `platform/index.html`. The screen's software: `device/player/`. Games kids send are stored on the screen's **microSD card**, not in the browser (a page reload always starts fresh).

## 3. The games (3 projects, 25 missions)
| Game | Missions | What kids learn |
|---|---|---|
| **תפוס את החפרפרת** (whack-a-mole) | 8 | events, variables (points, hearts, time), types (gold, bombs), randomness, a speed-up loop, their own level |
| **משחק הסנייק** (snake) | 8 | arrow events, conditions (touching food / body / obstacle), lists (the body grows), order, an algorithm that plays by itself |
| **הציפור הקופצת** (jumping bird, new) | 9 | physics: gravity and the jump change the variable "speed"; points for pipes, crashes, coins, hearts, a time loop, their own level |

Each mission: a guess before running ("what will happen?"), the rule blocks, goals that tick green, hints from Biti (the robot), a "▶ check" button that tests a rule, and **שלח למסך** (send to the screen) on the last mission.

## 4. The screen
Waveshare **ESP32-S3-Touch-LCD-5**: 5", 800×480, 5-finger touch, ESP32-S3 (2 cores, 240 MHz), 8 MB PSRAM, 16 MB flash, microSD, Wi-Fi + Bluetooth, a battery socket (BAT, 3.7 V LiPo), no speaker, no buttons (touch only).
https://www.waveshare.com/esp32-s3-touch-lcd-5.htm

On the screen: **המשחקים שלי** (my games) shows a card for every game sent; **ניהול** lists them with a delete button; ⌂ returns to the menu. The bottom-left of the menu shows the software version.

## 5. How to use it (the short way)
1. Open the platform in **Chrome**. Pick a game → its intro → "בוא נתחיל".
2. Connect the screen with a USB-C **data** cable. Click **חבר את המסך** once and pick "USB JTAG/serial debug unit".
3. Build the mission's rules, press **הרץ**, reach the goals. Press **שלח למסך**: the screen shows "קיבלתי!" and the game is on it.

### Keeping the screen up to date
Open https://gurmanguy.github.io/kids-lab/flash/ and compare the version there with the one at the bottom-left of the screen's menu. Different → click **עדכן את המסך**, pick the screen, wait about a minute, then press **RESET** on the back of the board. Games on the card are kept.

## 6. When something doesn't work
| What happens | What to do |
|---|---|
| "המסך לא עונה" / the send fails | Close other tabs that use the screen (the update page, another platform tab). Click **חבר את המסך** and pick the screen again. Unplug and plug in the cable |
| The screen isn't in Chrome's list | Another program holds the port (Arduino, a serial monitor): close it. Or the cable is power-only: use a data cable |
| The screen is black or stuck after an update | Press **RESET** on the back of the board |
| "אין כרטיס זיכרון" | Push the microSD card in until it clicks, press RESET |
| The platform got stuck | Reload the page (it starts fresh) |
| The screen shows "KIDS LAB · WHAT THIS SCREEN CAN DO" | That is the showcase app (`device/showcase`). Run the update page to put the games back |

## 7. What was tested
- **Platform QA:** 2,653 automatic checks pass on every change: every mission is solvable, goals are positive, no dead ends, every block and button works, texts are Hebrew and short, every game is fair (e.g. the bird passes 40 pipes at every speed), the game file is valid for the screen.
- **Platform = screen:** every mission of all 3 games runs on the screen step by step exactly as on the platform (22/22 cases match).
- **USB:** 280 sends in a row with no failure. The screen draws at its full refresh rate (~39 frames per second).

## 8. Task for your Claude: research the next games

**Kick-off prompt (paste into a new Claude chat, with deep research on):**
> Read https://github.com/Gurmanguy/kids-lab/blob/main/docs/07-PARTNER-BRIEF.md (and the repo's `contracts/` and `docs/01-DEVICE-CONSTRAINTS.md` for the screen's limits). Then run a deep research for section 8: at least 50 candidate games for Kids Lab, each based on a proven, popular game, from Google Play, the Apple App Store, nostalgic classics and coding platforms. Rank them by these priorities, in this order:
> 1. **Learning value**: teaches a clear coding idea, ideally one our 3 games don't teach yet, in 6–9 missions that build on each other.
> 2. **Fits the screen**: touch only, no sound, 800×480, simple compact art, whole-number game steps that run the same on the platform and the screen.
> 3. **Fun and proven**: kids 8–12 already love it (downloads, charts, a known classic).
> 4. **Small to build**: a new engine and art we can finish and test in a few nights.
> 5. **Variety**: a new kind of touch or game compared to snake, whack-a-mole and the jumping bird.
> Deliver: the full table (all fields in section 8), then the top 10 with the reasoning, and a suggested order to build them.
**Goal:** a list of **at least 50** candidate games for Kids Lab, each based on a **proven, popular** game, that fit both the learning path and the screen.

**Look in:**
- Google Play and the Apple App Store: top free and top kids' games, casual and arcade charts, all-time hits.
- Classic and nostalgic games: arcade, Atari, Nintendo (Game Boy and NES), Nokia phone games, Flash games, board and paper games turned digital.
- Games already used to teach coding (Scratch's most-remixed projects, Code.org, MakeCode Arcade) for what kids love building.

**For each game, give:**
1. Name, the original it is based on, and why it is popular (proof: downloads, chart place, a classic).
2. The core loop in one line, and how it would look on our screen (touch only: tap, swipe, drag; no buttons, no sound).
3. **What the kid would learn:** which coding ideas its missions teach (events, variables, conditions, loops, lists, randomness, physics, order, state, AI that plays by itself).
4. **A mission path sketch:** 6–9 missions from "design it" to "my own level", each adding one rule block.
5. **Fit with the screen:** 1–5, with the reason. Limits: 800×480, about 39 refreshes per second, game steps of 0.05 s or more with whole-number positions (the platform and the screen must compute exactly the same game), very little free program space (the player's 3 MB partition is 98% full; art must be compact, few big pictures), Hebrew text only as images, tap and swipe only (no drag or hold yet), one player at a time on one screen.
6. Fun for ages 8–12 (1–5), how hard it is to build (1–5), and how different it is from what we have (snake, whack-a-mole, jumping bird).

**Then:** rank all of them, and recommend the **top 10** with the reasoning, grouped by what they would add to the course (a new coding idea, a new kind of touch, a new kind of game).
Keep the names generic: our games are our own versions with our own art, never copies of a brand's name, characters or look.
