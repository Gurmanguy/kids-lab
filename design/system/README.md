# Kids Lab

The design system for **סדנת הבונים** (Kids Lab): the platform where kids aged 8–12 build games with actions, and **Biti OS**, the 5″ screen they play them on. One system for both: the device uses the same symbols and the 16-color device palette.

## Principles
1. **Icons first, few words.** Every action, trigger and code idea has its own icon. Text is one short Hebrew verb; explanations live in tooltips.
2. **One symbol per idea, everywhere.** A star always means points. A diamond with "?" always means "if". The same icon on the platform, the device and in Biti's messages.
3. **Shape tells you what it is.** Rounded = press me (buttons, 12px). Square-ish with a grip = pick me up (actions, 8px). Square tag with a hole = a name (variables, 3px).
4. **Color tells you the category**, and never alone: every color comes with an icon or a word.
5. **What you see is what the device shows.** The preview shows the same game art the device shows: it is drawn once, on the platform, and exported.

## Voice
- Kid-facing text is Hebrew, addressing a boy, short and direct: "גרור", "לחץ", "נסה".
- A failure says what happened and what to try, never blame: "הראש יצא מהלוח! איזה קיר חסר?"
- A success says what the kid built: "בנית את זה עם רשימה!"
- The same word in the mission, Biti and the action label. Never two names for one thing.
- The toolbox items are called **פעולות** (actions).

## Color
- **Platform**: `bg`, `panel`, `ink`, `muted`, `line`, `accent`. Light and dark themes.
- **Categories** (`cat-*`): one color per kind of idea. All pass 4.5:1 with white, so badges always carry white glyphs.
- **Variables** (`var-*`): each variable keeps one color everywhere: tag, memory chip, code view.
- **Stages** (`stage-1`…`stage-4`): teal, orange, blue, pink in the side rail. Done stages turn `go` green.
- **Questions** use `question` teal, and only questions.
- **Device** (`device-*`): the 16 colors of the device's own interface and icons. Game art is exported from the platform and may use more.

## Type
`display` (Varela Round) for titles, `body` (Rubik) for everything else, `mono` for values and coordinates. Both are Google Fonts (Hebrew + Latin). The device has no Hebrew font: Hebrew reaches it as small pictures, and digits use a 5×7 bitmap font.

## Iconography
**Grammar:** a 24×24 glyph with 2px round strokes, drawn white on a 32×32 badge (radius 8) in its category color. One idea per icon, no text inside, readable at 32px. The device draws the same badges with device colors.

**Ordinary UI icons** (play, stop, settings, close) come from **Lucide** (ISC license), pinned to one version, drawn in `ink`. Everything that teaches code, and every game action, is our own icon from the sets below.

### Code ideas (every project)
| Icon | Idea | Category |
|---|---|---|
| `when` | When (an event) | `cat-event` |
| `start` | When the game starts | `cat-event` |
| `loop` | Loop (repeat) | `cat-loop` |
| `every-step` | Every step (the main loop) | `cat-loop` |
| `if` | If (a condition) | `cat-condition` |
| `else` | Otherwise | `cat-condition` |
| `compare` | Compare (> = <) | `cat-condition` |
| `variable` | Variable | `cat-variable` |
| `list` | List | `cat-list` |
| `random` | Random | `cat-random` |
| `timer` | Timer / every N | `cat-time` |
| `order` | Order of actions | `cat-order` |

### Snake actions (DO)
| Icon | Action | Category |
|---|---|---|
| `turn-up` | Turn up | `cat-move` |
| `turn-down` | Turn down | `cat-move` |
| `turn-left` | Turn left | `cat-move` |
| `turn-right` | Turn right | `cat-move` |
| `turn-safe` | Turn to a safe direction | `cat-move` |
| `grow` | Grow by N | `cat-list` |
| `shrink` | Shrink by N | `cat-list` |
| `food-new` | Food in a new place | `cat-game` |
| `speed-up` | Speed +1 | `cat-time` |
| `speed-down` | Speed -1 | `cat-time` |
| `score-add` | Points +N | `cat-score` |
| `score-sub` | Points -N | `cat-score` |
| `game-over` | Game over | `cat-end` |
| `win` | Win | `cat-win` |
| `message` | Message | `cat-order` |

### Snake triggers (WHEN)
| Icon | Trigger | Category |
|---|---|---|
| `press-up` | When pressing up | `cat-keys` |
| `press-down` | When pressing down | `cat-keys` |
| `press-left` | When pressing left | `cat-keys` |
| `press-right` | When pressing right | `cat-keys` |
| `food-dir-up` | If the food is up | `cat-brain` |
| `food-dir-down` | If the food is down | `cat-brain` |
| `food-dir-left` | If the food is left | `cat-brain` |
| `food-dir-right` | If the food is right | `cat-brain` |
| `danger-ahead` | If there is danger ahead | `cat-brain` |
| `touch-food` | When the head touches food | `cat-condition` |
| `touch-wall` | When the head touches a wall | `cat-condition` |
| `touch-obstacle` | When the head touches an obstacle | `cat-condition` |
| `touch-body` | When the head touches the body | `cat-condition` |
| `every-n` | Every N steps | `cat-time` |
| `score-at` | When points reach N | `cat-score` |
| `length-at` | When length reaches N | `cat-list` |

### Symbols
star (points), heart (lives), clock (time), target (goal), question (predict), check (done), trophy (win), stop (game over), screen (runs on the device), wall (obstacle).

**New projects** (Whack-a-Mole, the jumping bird) add their own action and trigger sets in the same grammar, reusing the code-idea icons and the category colors.

## Measurements
| Thing | Size |
|---|---|
| Icon badge (SVG) | 32×32, glyph in a 24×24 area, 2px round strokes, badge radius 8 |
| Action tile (panel) | 44 high, 44-wide icon strip, 24px icon, radius 10 |
| Rule-row tile | 40 high, 40-wide icon strip, 22px icon (fits every icon, including the wide touch icons) |
| Rule-row arrow | 32px ink circle, 20px white arrow, 3px stroke |
| Icon button | 40×40 (34 inside Biti's bubble), radius 12 |
| Game-memory tile | 52 high, fixed width |
| Touch targets | 40px on the platform, 75px on the device |
| Spacing | 4 · 8 · 12 · 16 · 24 |
| Radius | tag 3 · action 8 · tile 10 · button 12 · card 16 · round 999 |

The same values are the `size-*`, `space-*` and `radius-*` tokens.

## Components
Action tile · Rule row · Variable tag · Memory chip · Icon button · Run button · Predict card · Goal card · Biti bubble · Stage badge. Each has a live preview and its rules on the Components page.

## Accessibility
Text 4.5:1 on its ground in both themes. Touch targets at least 40px on the platform and 75px on the device. Every icon-only button has a label and a tooltip. Motion respects `prefers-reduced-motion`.

## Credits
The "otherwise" icon (else.svg) is the "split" icon from Lucide (lucide.dev), ISC License, Copyright (c) Lucide Contributors.
