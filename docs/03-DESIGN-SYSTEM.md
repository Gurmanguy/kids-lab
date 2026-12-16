# 03 · Design System

Identity, colors, type, icons, and components for **Sadnat HaBonim** (the platform) and **Biti OS** (the device).
The platform and the device share one system. The device's own interface uses the 16-color palette; game art is drawn once, on the platform, and exported to the device.

**The exact values (colors, sizes, spacing) live in `design/system/tokens.json`.** The tables below copy them; if they differ, the tokens are right.

Version 0.2 · Updated Dec 16, 2026

---

## 1. Identity
| | |
|---|---|
| **Product name** | סדנת הבונים (Sadnat HaBonim, "The Builders' Workshop") |
| **Device OS name** | Biti OS |
| **Mascot** | **Biti** (ביטי), a helper robot |
| **Personality** | Curious, encouraging, a little funny, never condescending |
| **Promise to the kid** | "You're building a real game, and I'm right here with you." |
| **Mood** | Soft cyberpunk for kids: pastel + neon, rounded, warm, never scary |

## 2. Logo
- **Mark**: a 4-point sparkle (✦) inside a rounded square, with a **cyan / purple / pink** diagonal gradient.
- **Full logo**: the mark + "סדנת הבונים" set in Varela Round. In RTL the mark sits on the right.
- **Sizes**: mark alone from 24 px, full logo from 120 px wide.
- **Clear space**: at least half the mark's height on every side.
- **Device version**: flat, no gradient (purple `#6A4CFF`, white sparkle).
- **Don't**: stretch, rotate, recolor, or add shadows.
- Files: `assets/logo-mark.svg`, `assets/logo-full.svg`, `assets/logo-device.svg`.

## 3. Biti (the mascot)
- Rounded square body in purple `#6A4CFF`, dark face screen `#1F1B45`, light cyan eyes `#9FE8F2`, antenna with a pink ball `#FF5FA2`, white smile.
- **Poses (to draw in Phase 0)**: neutral · waving · thinking · happy · surprised · explaining.
- **Device version**: 140×140, drawn in code (start and receive screens).
- **Voice**: short sentences, first person ("אני אעזור"), speaks to the kid directly.
- File: `assets/biti.svg`.

## 4. Color
### 4.1 Platform tokens (light mode)
| Token | Value | Use |
|---|---|---|
| `--bg` | `#EEF0FB` | Page background |
| `--panel` | `#FFFFFF` | Cards |
| `--ink` | `#1D1B3A` | Text |
| `--muted` | `#5D5A85` | Secondary text |
| `--line` | `#D9DBF0` | Borders |
| `--accent` | `#5B3FE6` | Primary action, selected states (Biti and the logo stay `#6A4CFF`) |
| `--go` | `#157A55` | Run button, "done" |
| `--bad` | `#C0392B` | Failure messages |
| `--question` | `#0B6E7C` | The guess question only |
| `--flash` | `#FFD84D` | The rule running now |
| `--night` | `#1F1B45` | The goal card, the device frame |

Dark mode (`?dark`) uses the same tokens with dark values. **Open:** the platform's dark values and the ones in `tokens.json` are not the same yet.

### 4.2 Block category colors
| Category | Color |
|---|---|
| Event, loop | `#B05A00` |
| Condition, win | `#157A55` |
| Variable, score | `#A34F00` |
| List | `#C2410C` |
| Movement | `#1666B0` |
| Keys / controls, time | `#0B6E7C` |
| Game actions, random | `#8A4FD6` |
| Brain, game over | `#C0392B` |
| Order | `#5B3FE6` |
| Design | `#0B7A7A` |

### 4.3 Variable colors (fixed across the whole system)
| Variable | Color |
|---|---|
| `x` | `#C2410C` |
| `y` | `#1666B0` |
| `direction` (כיוון) | `#7048E8` |
| `food.x` | `#2B7A3B` |
| `food.y` | `#0B6E7C` |
| `score` (נקודות) | `#A34F00` |
| `length` (אורך) | `#B4245B` |
| `body.length` (אורך הגוף) | `#8A4FD6` |
| `edge x` (גבול) | `#5C677D` |
| `edge y` (גבול) | `#4A5468` |

### 4.4 Device palette (16 colors, for the device's interface and icons)
| # | Name | HEX | Use |
|---|---|---|---|
| 0 | Night | `#1F1B45` | Grid background |
| 1 | Night light | `#2A2560` | Alternate tile |
| 2 | White | `#FFFFFF` | Text, eyes |
| 3 | Ink | `#1D1B3A` | Text on light |
| 4 | Purple | `#6A4CFF` | UI, Biti |
| 5 | Cyan | `#12B5CB` | Default snake |
| 6 | Pink | `#FF5FA2` | Highlights |
| 7 | Mint | `#2BC48A` | Success |
| 8 | Orange | `#F2A33A` | Warning, fruit |
| 9 | Red | `#E0435B` | Danger, lives |
| 10 | Blue | `#1C7ED6` | Water |
| 11 | Yellow | `#FFD84D` | Stars, coins |
| 12 | Green | `#2F9E44` | Trees, plants |
| 13 | Brown | `#8B5A2B` | Ground, basket, mole |
| 14 | Gray | `#5C677D` | Walls |
| 15 | Light gray | `#D9DBF0` | Frames |

## 5. Typography
| | Platform | Device |
|---|---|---|
| Headings | **Varela Round** | Hebrew as pictures (Rubik Bold) |
| Body | **Rubik** 400 / 500 / 700 | Hebrew as pictures |
| Numbers, code | ui-monospace | A 5×7 bitmap font: digits and Latin only |

The device has no Hebrew font: fixed texts are pictures in `device/player/heb.h`, and game names (30 px) and messages (26 px) travel inside the game file.

## 6. Icons (32×32)
The icons that exist today are in `design/icons/` (58: code ideas, Snake, symbols, food). The Whack-a-Mole and bird icons exist only inside `platform/index.html` and still have to be added. The first wish list:

**Game**: snake head · snake body · apple · banana · cherry · watermelon · star · diamond · coin · heart · basket · mole · hole · hammer · wall · bomb · mushroom
**UI**: run · pause · stop · back · home · settings · trophy · check · lock · add · send to screen · up / down / left / right arrows
**Characters**: Biti (6 poses)

Rules: 2 px outline, simple shapes, max 4 colors per icon, readable at 32 px.

### 6.1 Symbol dictionary
The full list with ids is the contract `contracts/symbols.md`. Each game idea has exactly one symbol, and that symbol means the same thing everywhere: the device top bar, game memory, goals, actions and Biti's messages. A kid should be able to recognize "points" without reading.

Score is always a star, so **a star is not a food** (decided, D5). Food is drawn as whatever the kid picked in the design mission.

## 7. Components
### Platform
| Component | Look |
|---|---|
| **Command block** | Rounded card (14 px), category-tinted background, icon in a colored badge, small bottom shadow |
| **Start block** | Solid "tab" in the category color, white text |
| **Main loop** | Dashed orange frame with a round counter |
| **Variable tag** | Pill in the variable's color, white text |
| **Primary button** | Run: mint, bottom shadow, presses down |
| **Card** | White, `--line` border, 16 px corners |
| **Biti bubble** | 2 px purple border, one sharp corner pointing at Biti |
| **Top bar** | Thin row: logo, steps, progress. Opens on hover |

### Device (Biti OS) screens
| Screen | Layout |
|---|---|
| **Start** | Biti on a dark screen while the memory card loads (no name: the device knows nothing about the kid) |
| **My games** | Title, how many games, "ניהול", and 3 cards at a time, newest first; swipe for more. The software version at the bottom |
| **ניהול** | All the games in a list, each with a red delete button that asks first |
| **Game** | Top bar (40 px) with ⌂ and the score; the game fills the rest |
| **Receive** | Biti and a progress bar, then "קיבלתי!" with a green check. No emoji |

## 8. Motion
- **Platform**: 150–250 ms, ease-out. No motion without a reason. Respect `prefers-reduced-motion`.
- **Device**: small areas may move smoothly (the bird, moles, score effects). Never a full-screen animation.

## 9. Accessibility
- Text contrast at least 4.5:1.
- Never rely on color alone: yes / no also show ✓ / ✗, and variables also show their name.
- Every action is reachable by keyboard (on the platform).

## 10. Files
| File | What |
|---|---|
| `assets/logo-mark.svg` | Mark only |
| `assets/logo-full.svg` | Mark + name |
| `assets/logo-device.svg` | Flat version for the device |
| `assets/biti.svg` | Biti, neutral pose |
