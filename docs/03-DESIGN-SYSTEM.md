# 03 · Design System

Identity, colors, type, icons, and components for **Sadnat HaBonim** (the platform) and **Biti OS** (the device).
The platform and the device share one system. The only difference: the device is limited to the 16-color palette and the icon set.

Version 0.1 (draft) · Updated Dec 1, 2026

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
- **Device versions**: 64×64 and 32×32, palette colors only.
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
| `--accent` | `#6A4CFF` | Primary action, Biti |
| `--cyan` | `#12B5CB` | Secondary |
| `--pink` | `#FF5FA2` | Highlight, "new" |
| `--mint` | `#2BC48A` | Success, Run button |
| `--flash` | `#FFD84D` | Block currently running |

Dark mode uses the same tokens with dark values (see the prototype).

### 4.2 Block category colors
| Category | Color |
|---|---|
| Start / events | `#F2A33A` |
| Variables | `#E0811A` |
| Rules (conditions) | `#2BC48A` |
| Movement | `#4C97FF` |
| Keys / controls | `#12B5CB` |
| Lists | `#C2410C` |
| Game actions | `#A35CFF` |
| Brain | `#FF7A59` |
| Design | `#0FA3A3` |
| AI | `#FF5FA2` |

### 4.3 Variable colors (fixed across the whole system)
| Variable | Color |
|---|---|
| `x` | `#E8590C` |
| `y` | `#1C7ED6` |
| `direction` (כיוון) | `#7048E8` |
| `food.x` | `#2F9E44` |
| `food.y` | `#0C8599` |
| `score` (נקודות) | `#E67700` |
| `length` (אורך) | `#D6336C` |
| `body.length` (אורך הגוף) | `#AE3EC9` |
| `edge` (גבול) | `#5C677D` |
| `body` (גוף) | `#C2410C` |

### 4.4 Device palette (16 colors, mandatory for game content)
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
| Headings | **Varela Round** | Rubik Bold (bitmap) |
| Body | **Rubik** 400 / 500 / 700 | Rubik Regular (bitmap) |
| Code | ui-monospace | — |
| Sizes | 12 / 13 / 14 / 15 / 17 / 20 / 22 / 34 | **16 / 24 / 32 only** |

Device: embedded font, subset of Hebrew + digits + basic Latin, with RTL support.

## 6. Icons (base set, 32×32, device palette only)
**Game**: snake head · snake body · apple · banana · cherry · watermelon · star · diamond · coin · heart · basket · mole · hole · hammer · wall · bomb · mushroom
**UI**: run · pause · stop · back · home · settings · trophy · check · lock · add · send to screen · up / down / left / right arrows
**Characters**: Biti (6 poses)

Rules: 2 px outline, simple shapes, max 4 colors per icon, readable at 32 px.

### 6.1 Symbol dictionary (draft, to be finalized)
Each game idea has exactly one symbol, and that symbol means the same thing everywhere: the device top bar, game memory, goals, actions and Biti's messages. A kid should be able to recognize "points" without reading.

| Idea | Symbol | Colors | Status |
|---|---|---|---|
| Score / points | Star | Yellow `#FFD84D`, brown outline | Used in builder.html |
| Lives | Heart | Red `#E0435B` | Proposed |
| Time / countdown | Clock | Cyan `#12B5CB` | Proposed |
| Goal / mission | Target | Yellow on Night | Used in builder.html |
| Question / predict | "?" badge | Teal `#0B6E7C` | Used in builder.html |
| Goal done | Check | Mint `#2BC48A` | Used in builder.html |
| Runs on the device | Screen | Purple `#6A4CFF` | Used in builder.html |
| Wall / danger | Brick wall | Gray `#5C677D` | Proposed |
| Food | The food the kid picked in design (apple, cherry, star, diamond, coin, heart) | Per icon | Used in builder.html |

Open question: a star is both "score" and a food choice. Either remove star from the food list, or accept that the two share a symbol.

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
| **Boot** | Biti waving + "היי {name}!" for 2 seconds |
| **Menu** | 2 big buttons: My Games · Receive a Game |
| **My Games** | Grid of 3×2 cards per page, next / previous page |
| **Game** | Top bar (40 px), grid in the middle, controls per the scheme |
| **Receive** | Biti "waiting...", then "got it! 🎉" |

## 8. Motion
- **Platform**: 150–250 ms, ease-out. No motion without a reason. Respect `prefers-reduced-motion`.
- **Device**: no continuous animation. Press feedback = color swap on the next frame.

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
