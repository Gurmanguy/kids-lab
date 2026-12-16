# 01 · Device Constraints (Device Profile)

**Rule:** every piece of content, every block, and every screen in the platform must fit the limits in this document.
If it doesn't run well on the device, it doesn't go into the platform.
**The numbers live in one file: `contracts/device-profile.json`.** If another document says something else, the profile is right.

Version 1 · measured on the real board on Dec 15, 2026

---

## 1. Hardware
| Part | Value | Source |
|---|---|---|
| Board | Waveshare **ESP32-S3-Touch-LCD-5**, SKU 28117, Standard (800×480), With Touch | Order |
| CPU | ESP32-S3, dual-core Xtensa LX7, up to 240 MHz | Waveshare |
| Memory | 16 MB flash · 8 MB PSRAM · 512 KB SRAM | Waveshare |
| Screen | 5″ IPS, **800×480**, RGB interface | Waveshare |
| Refresh rate | **39 Hz** | Measured |
| Touch | Capacitive, 5 points | Measured |
| Connection | USB-C | Waveshare |
| Battery | MX1.25 connector for a 3.7 V LiPo (**not used in the POC**) | Waveshare |
| Memory card | microSD slot: **the games are stored here** | Measured |
| Other | Wi-Fi / BLE (**not used** by the player) | Waveshare |
| Sound | **None:** no speaker on the board. Content has no sound | Board |

## 2. Content limits (what a game may contain)
| Topic | Limit | Why |
|---|---|---|
| **Play area** | 800×440 px, under a 40 px top bar | One full-screen board in every game |
| **Game step** | Each game has its own: Snake 120–395 ms, Whack-a-Mole 100 ms, the bird 50 ms | Touch and drawing keep up; the picture itself refreshes 39 times a second |
| **Drawing** | Redraw only what changed, once, right after a refresh. **Never a full redraw during play** (27 ms) | No flicker. Smooth movement between steps is fine when only small areas change (the bird) |
| **Rules** | At most **24** rules, **1–3** actions each, no conditions inside rules | Simple for kids; the same check on both sides |
| **Obstacles (Snake)** | At most **20** | |
| **Art** | Exported from the platform's own drawings (`device/tools/make_art.py`), small and compact | The player's program space is almost full (see below) |
| **The device's own interface** | The 16-color device palette | Consistent look |
| **Text** | Game title at most **20** characters, message at most **40**, at most **10** different messages per game | Small screen |
| **Hebrew** | Only as pictures: the device has no Hebrew font and no emoji | `heb.h` for fixed texts; names and messages come inside the game file |
| **Network** | **None** at play time | The device is cable-only |
| **Game file** | At most **16 KB** | |
| **Storage** | At most **50 games**, on the microSD card | |

**Program space.** The chip has 16 MB of flash, but the player's partition is 3 MB, and the Dec 16 release uses 98% of it. A new game with new art needs space freed (or a new partition layout) first.

## 3. Input (controls)
| Game | Control |
|---|---|
| Snake | Swipe anywhere; a tap starts a self-playing snake |
| Whack-a-Mole | Tap a hole |
| The jumping bird | Tap the board |

**Not built:** drag and hold. There is no D-pad and there are no physical buttons (decided on Day 1).

**Touch rules**
1. Targets inside a game are at least **75 px**.
2. A touch counts the moment the finger goes down.
3. Quick touches wait in a queue: 2 in Snake, 4 in Whack-a-Mole.
4. A touch never acts on a screen it opened.

## 4. Device UI (Biti OS)
| Topic | Rule |
|---|---|
| My games | 3 cards at a time, newest first; a swipe moves one card. "ניהול" opens the list with delete buttons |
| Opening a game | Only a tap opens a game; the menu never opens one by itself |
| Screen changes | Instant. No full-screen slides |
| Top bar | 40 px: home (⌂, top left), the score, and the clock or hearts when the game has them |

## 5. Determinism (platform and device must match)
- Randomness in a game comes **only** from a seeded PRNG (xorshift32); the seed is in the game file.
- **Whole numbers only** in game logic. The one exception is Whack-a-Mole's mole time (`contracts/whack-rules.md` §1); new games don't add more.
- A fixed order in every step, written in each game's rules file in `contracts/`.
- Every rule piece is defined once there, and implemented the same in JS and C++.

## 6. Device profile (machine-readable)
`contracts/device-profile.json`. One file per board: a new kind of screen gets its own profile, and every game is checked against it.

## 7. Day-1 measurements (Dec 15, 2026, firmware `device/daytest`)
**Findings:** (1) Draw each tile once (never clear-then-draw) and right after a refresh (vsync): this removed the tile flicker at 6 and 8 steps per second. (2) **Writing to the internal flash (580 ms for 16 KB) makes the whole screen flicker**, even with the screen dimmed: not acceptable. Games are stored on a **microSD card** (microSDHC 16–32 GB, FAT32; SDMMC 1-bit mode on GPIO 12/11/13, CS/DAT3 = expander EXIO4 high): **16 KB in 84 ms with no flicker at all (verified by eye)**. The device never writes to internal flash during use. Plan B: run code from PSRAM (ESP-IDF build). (3) The USB port is the chip's own (VID 303A), so Web Serial works with no driver; opening the port may reboot the board, so the platform waits ~2 s before `hello`. (4) PSRAM writes only 17 MB/s while the screen is on (internal RAM: 653 MB/s): the screen's refresh uses most of the PSRAM bandwidth. Keep working buffers in internal RAM; tile drawing is still fast enough.

| # | Measurement | How | Result |
|---|---|---|---|
| 1 | Real refresh rate | Test firmware | **39 Hz** ✓ |
| 2 | Draw one 40 px tile | Test firmware | **0.24 ms** (a 32-tile step: 5.3 ms) |
| 3 | Draw the full screen | Test firmware | **27 ms**: never during play |
| 4 | Touch latency (press to feedback) | Test firmware | **1.3 ms** read + draw; feels instant |
| 5 | USB round trip, 16 KB | Test firmware | **205 ms** (32 chunks of 512 B) ✓ |
| 6 | Sound | Is there a speaker? | **No** |
| 7 | Touch points | How many fingers at once | **5** ✓ |
