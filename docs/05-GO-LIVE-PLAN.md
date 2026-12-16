# 05 · POC go-live plan: from the platform to the screen

**Goal:** a kid builds a game on the platform, presses "שלח למסך", and the game runs on the device exactly as it ran in the platform.

> **Where it ended up (Dec 16, 2026):** Milestone A is built, and the jumping bird was added after it: 3 games, QA 2653/2653, 22/22 missions identical on the screen, 280 sends in a row with no failure. The steps below are kept as the record of the plan, with the numbers of their time.

**Where we stand**
| Part | Status |
|---|---|
| Platform: missions, rules, game memory, QA (2653 checks) | ✓ done |
| Platform: builds and validates the game file (`buildGameFile`, `checkGameFile`) | ✓ done |
| Platform: "שלח למסך" | ✓ real USB (Web Serial), A4 |
| Device: screen, touch, SD card, USB (Day 1, Gate D) | ✓ done |
| Device: Snake and Whack test builds (game built in) | ✓ done, smooth |
| Device: runs a game **file** (the kid's rules) | ✓ player-1, A1; same as the platform in every mission (A2), the bird included |
| Device: receives a game over USB | ✓ A3 |

The chain this plan built: **file → USB → SD → the device runs the kid's rules.**

---

## Milestone A · Demo-ready (before the presentation)
Every step ends with a check that must pass. Nothing moves on with a failing check.

| # | Step | Who | Done when |
|---|---|---|---|
| A0 | **Snake board 20×11 in the platform** (the device's full screen, 40 px tiles): arenas laid out again, start row, painting, missions and hints tuned, the platform's screen frame. Whack-a-Mole already fills the screen. | Claude | QA passes for both projects; the platform board and the device board are the same size |
| A1 | **Device player:** one firmware with both templates (Snake, Whack) and a rule engine in C++ that follows `snake-rules.md` and `whack-rules.md` (same phases, same order, same seed). Reads a game file from the SD card. | Claude | Both test builds' games run from a file instead of being built in |
| A2 | **Same game on both sides (parity test):** for each mission's reference solution, the platform and the device run the same file, seed and inputs for 300 steps and compare the final state. | Claude | All missions of both projects match exactly |
| A3 | **USB receive:** `usb-protocol.md` on the device (`hello`, `put`, `chunk`, `done`, CRC), the "מקבל משחק…" screen, save to SD, then "המשחקים שלי" with the new card glowing. | Claude | A PC script sends every mission's file 20 times without a failure |
| A4 | **Real "שלח למסך":** Web Serial in the platform: pick the device once, wait for the boot, send with a real progress bar, clear Hebrew errors (not connected, busy, invalid), retries. | Claude | From the platform in Chrome, each project's last mission plays on the device |
| A5 | **Hebrew on the device without a font:** the platform draws the game's name and messages as small images and puts them in the file; the device only shows them. | Claude | The kid's game name appears in Hebrew on the device |
| A6 | **Games menu on the device ("המשחקים שלי"):** the home screen is a strip of big game cards (the game's picture, its Hebrew name, the project's icon), newest first, swipe to scroll, tap to play. In a game, a small "⌂" in the corner goes back to the menu. Up to 50 games. | Claude | Every game on the SD card shows as a card and opens; ⌂ returns to the menu |
| A7 | **Loading experience** (below) on both sides, in step with each other | Claude | A send looks the same on the platform and on the device, from the first byte to playing |
| A8 | **Demo kit:** the demo games sent to the screen before the talk (in case USB fails during it; the device has no built-in games), a short demo script, a backup video. | Claude + you | A full dry run passes twice in a row |

### The loading experience (A7)
| Moment | Platform | Device |
|---|---|---|
| Not connected | "שלח למסך" shows a plug icon; the first click opens Chrome's device picker (once per session) | Whatever is on the screen keeps going |
| Connected | A chip in the top bar: "המסך מחובר · 3 משחקים" | Nothing changes |
| Sending | A progress bar driven by the device's real acks | Any screen (menu or a game) switches to "מקבל משחק…": Biti and the same progress bar |
| Saved | "״השם״ נמצא על המסך!" | "קיבלתי!" with the green check (the platform's check animation), then the new card glows at the front of the menu for 3 seconds. A tap opens it; the game never opens by itself (changed Dec 15) |
| Sent again (same game) | "עודכן על המסך" | The card is replaced, not duplicated, with a small "עודכן" tag |
| Failed (unplugged, invalid, full) | A clear Hebrew sentence and "נסה שוב"; nothing half-saved | "המשחק לא הגיע" for 2 seconds, then back to where it was |

**Decisions for the demo (recommended):**
- **Board size (decided):** Snake moves to **20×11 on both sides**, full screen on the device (A0). A smaller board in the middle of the screen looks cut.
- **Show both games:** Whack-a-Mole impresses most on the screen, and Snake shows the rules best.
- **Optimizations** (drawing only the changed part of a hole, prepared stars, 2 cores): only if A1–A6 are done.

**The demo flow (about 4 minutes):**
1. The menu → the Whack-a-Mole intro.
2. Mission 3: one rule ("נוגעים בחפרפרת → נקודות +1"), play on the platform.
3. "שלח למסך" → the game appears on the device → someone plays.
4. Change a rule (+5 instead of +1) → send again → the change shows on the screen right away.
5. Close with Snake (an obstacle rule), sent to the screen.

---

## Milestone B · After the demo (weekly sprints)
| Topic | What |
|---|---|
| Drawing headroom | Changed area only, prepared stars, 2 cores (target: 6 animated holes under 50% of a frame) |
| Device menu | Sort and folders, a real Hebrew font (deleting a game is done: "ניהול") |
| Test button | "See your rule work" instead of ▶ בדוק (decision pending) |
| Sound | No speaker on the board: an I2S amplifier and a small speaker on a free pin, or no sound |
| Classroom | Flashing station for 10–25 devices, SD card setup, case, cable, the teacher's checklist |
| Browsers | USB-drive fallback for Safari and Firefox |
| Design system | Sync the new icons, arenas, characters and device palette |

## Rules that stay
- QA passes before every commit and tag; a bug gets a failing general check first.
- The device never writes to internal flash during use (screen flicker); games go to the SD card.
- The screen starts before any game memory is taken.
- Each tile or hole is drawn once, right after a screen refresh.

## Status (player-1)
A0–A7 built and tested: platform QA 2206/2206; device parity 15/15 missions (every fingerprint matches); USB 300 sends, 0 failures.
Still needs a person: the full send from Chrome to the screen, the menu and loading screens on the device (A4, A6, A7 by eye), then A8.

## POC freeze (`poc-1`)
Snake mission 9 removed (8 missions). Both projects end with sending to the screen. Device: games list with delete, Whack rounds without a clock end after 60 s, Hebrew no-card message, the platform's art on both games. Demo kit: `docs/06-DEMO-KIT.md`.
The platform was frozen at `poc-1`; the jumping bird was added after it, on Dec 16.
