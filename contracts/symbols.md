# Symbol dictionary v1

One idea = one symbol, everywhere: the platform, the device and Biti's messages. A kid should recognize "points" without reading.
Icons use the device palette only (`device-profile.json`). Game art (arenas, figures) is separate: it is exported from the platform. The id is what game files and code use.

## Ideas (fixed meaning)
| Idea | Symbol | id | Colors (palette) |
|---|---|---|---|
| Score / points | Star | `star` | yellow 11, outline brown 13 |
| Lives (Whack-a-Mole, the bird) | Heart | `heart` | red 9 |
| Time / countdown (Whack-a-Mole) | Clock | `clock` | cyan 5 |
| Goal / mission | Target | `target` | yellow 11 on night 0 |
| Question / predict | "?" badge | `question` | white on teal (platform only) |
| Done | Check | `check` | mint 7 |
| Win | Trophy | `trophy` | yellow 11 |
| Game over | Stop square | `stop` | red 9 |
| Runs on the device | Screen | `screen` | purple 4 |
| Wall / obstacle | Bricks | `wall` | gray 14, lines night light 1 |

## Snake things
| Thing | id | Colors |
|---|---|---|
| Snake head | `snake_head` | the chosen snake color + white eyes |
| Snake body | `snake_body` | the chosen snake color |
| Food: apple | `apple` | red 9, leaf green 12, stem brown 13 |
| Food: cherry | `cherry` | red 9, stem green 12 |
| Food: diamond | `diamond` | cyan 5, shine white 2 |
| Food: coin | `coin` | yellow 11, ring orange 8 |
| Food: heart | `heart` | pink 6 |

**Star is not a food** (D5, decided): it only means points.

## UI icons (device screens)
`back`, `pause`, `play`, `home`, `arrow_up`, `arrow_down`, `arrow_left`, `arrow_right`, `send`, `lock`, `add`

## Rules for drawing
2 px outline, simple shapes, at most 4 colors per icon, readable at 32 px, no text inside icons.
