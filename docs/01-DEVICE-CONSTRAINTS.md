# 01 · Device Constraints (Device Profile)

**Rule:** every piece of content, every block, and every screen in the platform must fit the limits in this document.
If it doesn't run well on the device, it doesn't go into the platform.
Values marked ⚠️ are estimates and get measured on Day 1.

Version 0.1 (draft) · Updated Dec 1, 2026

---

## 1. Hardware
| Part | Value | Source |
|---|---|---|
| Board | Waveshare **ESP32-S3-Touch-LCD-5**, SKU 28117, Standard (800×480), With Touch | Order |
| CPU | ESP32-S3, dual-core Xtensa LX7, up to 240 MHz | Waveshare |
| Memory | 16 MB flash · 8 MB PSRAM · 512 KB SRAM | Waveshare |
| Screen | 5″ IPS, **800×480**, RGB interface | Waveshare |
| Refresh rate | **~39 Hz** ⚠️ (community measurement, 16 MHz pixel clock) | GitHub |
| Touch | Capacitive, up to 5 points ⚠️ | Waveshare |
| Connection | USB-C | Waveshare |
| Battery | MX1.25 connector for a 3.7 V LiPo (**not used in the POC**) | Waveshare |
| Other | TF card slot, Wi-Fi / BLE (**not used**) | Waveshare |
| Sound | **Unknown** ⚠️. Until verified, content has no sound | — |

## 2. Content limits (what a game may contain)
| Topic | Limit | Why |
|---|---|---|
| **Game type** | **Tile-based grid only** | Full-screen redraws are slow, so we redraw only changed tiles |
| **Grid size** | Max **16×10** tiles (landscape), or max **12×10** when controls sit on both sides | 800×480 minus top bar and controls |
| **Tile size** | At least **40 px** | Visibility and touch |
| **Game speed** | **2–10 ticks per second** | Safety margin below 39 Hz |
| **Entities on the grid** | Max **64** | Drawing and memory |
| **Lists** | Max **64** items per list | |
| **Variables** | Max **16** per game | Simple for kids, small memory |
| **Blocks** | Max **200** per game, nesting depth max **4** | Readability and performance |
| **Colors** | Only the **16-color device palette** (`03-DESIGN-SYSTEM.md` §4.4) | Consistent, exact rendering |
| **Graphics** | Only **icons from the icon set** (32×32). **No emoji, no images** | No emoji font on the device |
| **Text** | Game title max **20 chars**, message max **40 chars** | Small screen |
| **Font** | One font, 3 sizes (16 / 24 / 32), Hebrew + digits + basic Latin, RTL | Memory |
| **Animation** | No continuous animation, only tile-to-tile moves | Partial redraw only |
| **Network** | **None** at play time. AI runs only while building on the platform, and the result is saved into the game file | The device is cable-only |
| **Game file** | Max **16 KB** | Transfer and storage |
| **Storage** | Max **50 games** on the device | |

## 3. Input (controls)
Every game declares exactly **one control scheme**:

| Scheme | Description | Used by |
|---|---|---|
| `dpad_split` | Up/Down on one side, Left/Right on the other | Snake (if layout A) |
| `dpad_single` | 4-arrow cross on one side | Snake (if layout B) |
| `left_right` | 2 big buttons: left, right | Catch the Fruit |
| `tap_grid` | Tap a tile on the grid | Whack-a-Mole |
| `swipe` | Swipe on the grid (always on as a fallback for directional games) | Any directional game |

**Touch rules**
1. Buttons are at least **75×75 px** (~10 mm). 120 px or more is recommended.
2. **Immediate visual feedback**: the button looks pressed on the next frame, and only the button is redrawn.
3. **Input queue of 2**: presses between ticks are never lost.
4. **No touching the grid during fast play**, except with `tap_grid`.
5. A **swap sides** option for left-handed kids.
6. 8 px dead zone between neighbouring buttons.

## 4. Device UI (Biti OS)
| Topic | Rule |
|---|---|
| Navigation | **Pages** (next / previous). **No continuous scrolling** |
| Screen changes | Instant, or a simple swap. No full-screen slides |
| Effects | No transparency, shadows, or gradients over large areas |
| Top bar | 40 px: title, score, pause |
| Back button | Always in the same place (top corner) |

## 5. Determinism (platform and device must match)
- Randomness comes **only** from a seeded PRNG (xorshift32). The seed is stored in the game or set when the run starts.
- **Integers only** in game logic. No floats.
- Fixed order of execution in every tick: 1) input events, 2) brain, 3) step, 4) goal checks.
- Every block is defined once in the Block Book and implemented identically in JS and C++.

## 6. Device profile (machine-readable)
Used by the platform's **constraint checker** and by the device player.

```json
{
  "id": "waveshare-s3-lcd5-800x480",
  "version": 1,
  "screen": { "width": 800, "height": 480, "refreshHz": 39, "topBar": 40 },
  "grid": { "maxCols": 16, "maxRows": 10, "minCellPx": 40 },
  "tick": { "minPerSec": 2, "maxPerSec": 10 },
  "limits": { "entities": 64, "listItems": 64, "variables": 16, "blocks": 200, "nesting": 4, "fileBytes": 16384, "storedGames": 50 },
  "text": { "titleMax": 20, "messageMax": 40, "fontSizes": [16, 24, 32] },
  "palette": 16,
  "iconSize": 32,
  "controls": ["dpad_split", "dpad_single", "left_right", "tap_grid", "swipe"],
  "touch": { "minTargetPx": 75, "inputQueue": 2 },
  "network": false,
  "sound": false
}
```

## 7. Day-1 measurements (Dec 15, 2026, firmware `device/daytest`)
**Findings:** (1) Draw each tile once (never clear-then-draw) and right after a refresh (vsync): this removed the tile flicker at 6 and 8 steps per second. (2) **Writing to the internal flash (580 ms for 16 KB) makes the whole screen flicker**, even with the screen dimmed: not acceptable. Games are stored on a **microSD card** (microSDHC 16–32 GB, FAT32; SDMMC 1-bit mode on GPIO 12/11/13, CS/DAT3 = expander EXIO4 high): **16 KB in 84 ms with no flicker at all (verified by eye)**. The device never writes to internal flash during use. Plan B: run code from PSRAM (ESP-IDF build). (3) The USB port is the chip's own (VID 303A), so Web Serial works with no driver; opening the port may reboot the board, so the platform waits ~2 s before `hello`. (4) PSRAM writes only 17 MB/s while the screen is on (internal RAM: 653 MB/s): the screen's refresh uses most of the PSRAM bandwidth. Keep working buffers in internal RAM; tile drawing is still fast enough.

| # | Measurement | How | Result |
|---|---|---|---|
| 1 | Real refresh rate | Test firmware | **39 Hz** ✓ |
| 2 | Draw one 40 px tile | Test firmware | **0.24 ms** (a 32-tile step: 5.3 ms) |
| 3 | Draw the full screen | Test firmware | **27 ms**: never during play |
| 4 | Touch latency (press to feedback) | Test firmware | **1.3 ms** read + draw; feels instant |
| 5 | USB round trip, 16 KB | Test firmware | **205 ms** (32 chunks of 512 B) ✓ |
| 6 | Sound | Is there a speaker or a speaker connector? | yes / no |
| 7 | Touch points | How many fingers at once | **5** ✓ |
