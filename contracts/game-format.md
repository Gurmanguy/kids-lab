# Game file format v1

One game = one small JSON file, UTF-8. The platform writes it; the device reads it and runs it with its built-in template.
Only data, never code: the file says *which* template, *which* settings and *which* rules.

## 1. Shape
```json
{
  "formatVersion": 1,
  "template": "snake",
  "templateVersion": 1,
  "id": "g-7f3a2c",
  "title": "הנחש המהיר",
  "seed": 12345,
  "design": { },
  "rules": [ ]
}
```

| Field | Type | Rule |
|---|---|---|
| `formatVersion` | integer | This document = 1. The device rejects a version it doesn't know |
| `template` | string | `snake`, `whack` or `fly`. The device rejects a template it doesn't have |
| `templateVersion` | integer | Version of that template's rule menu (`snake-rules.md`, `whack-rules.md`, `fly-rules.md`). Today all are 1; any other version is rejected |
| `id` | string | Up to 12 characters, `[a-z0-9-]`. Made by the platform; sending the same id again replaces the game |
| `title` | string | 1–20 characters. Shown in "My games" and the top bar |
| `seed` | integer | 1 to 4294967295. Same seed = same game |
| `design` | object | Per template: `snake-rules.md` §2, `whack-rules.md` §5, `fly-rules.md` |
| `rules` | array | Per template: `snake-rules.md` §4–5, `whack-rules.md` §3–4, `fly-rules.md`. Up to 24 |

**No personal data**: no name, no class, no date in the file. (Kids' names stay on the platform.)

## 2. A rule
```json
{ "when": "touch_food", "do": [["score_add", 1], ["grow", 1], ["food_new"]] }
```
- `when`: one trigger id. Triggers with a number carry it as `"n"`: `{ "when": "score_at", "n": 10, ... }`
- `if`: **not built.** The platform never sends it and the device ignores it, so a rule with `if` would always run. Adding conditions needs a new `templateVersion`
- `do`: 1–3 actions; each is `[id]` or `[id, number]` or, for `message`, `["message", "text"]`

## 3. Validation
The platform checks a file before sending it; the device checks it again before saving. The device answers `version` for an unknown version or template and `invalid` for anything else (`usb-protocol.md`).

| Check | Platform | Device |
|---|---|---|
| Valid JSON, at most **16,384 bytes** | ✓ | ✓ |
| `formatVersion`, `template`, `templateVersion` are known | ✓ | ✓ |
| `id`: 1–12 characters of `[a-z0-9-]` | ✓ | ✓ |
| `title` is not empty | ✓ | ✓ |
| `title` at most 20 characters, `seed` in range | ✓ | — |
| Rules ≤ 24, actions per rule 1–3 | ✓ | ✓ |
| Every `when` and `do` id exists in the template's menu | ✓ | ✓ |
| Snake obstacles ≤ 20, on the board, none in the start row | ✓ | ✓ |

Not checked on the device: numbers inside rules (the platform offers only allowed values), and design values: an unknown color, food, arena or character becomes the first one in the list. Unknown extra fields are **ignored**, so newer platforms can add optional things.

## 4. Versions
- Adding an optional field: no version change.
- Adding a trigger or action: `templateVersion` + 1. Old devices refuse files that use it; files that don't use it stay at the old version.
- Changing what an existing id does: never. Make a new id instead.

## 5. Example: a complete Snake game
The same shape the platform builds (without the `img` pictures, see below).
```json
{
  "formatVersion": 1, "template": "snake", "templateVersion": 1,
  "id": "g-demo01", "title": "הנחש המהיר", "seed": 2026,
  "design": { "snakeColor": "cyan", "food": "apple", "arena": "jungle", "shape": "round", "speed": 3, "startLength": 3, "walls": false,
              "obstacles": [[6,1],[6,2],[6,7],[6,8]] },
  "rules": [
    { "when": "press_up", "do": [["turn_up"]] },
    { "when": "press_down", "do": [["turn_down"]] },
    { "when": "press_left", "do": [["turn_left"]] },
    { "when": "press_right", "do": [["turn_right"]] },
    { "when": "touch_food", "do": [["score_add", 1], ["food_new"], ["grow", 1]] },
    { "when": "touch_obstacle", "do": [["game_over"]] },
    { "when": "touch_body", "do": [["game_over"]] },
    { "when": "score_at", "n": 10, "do": [["speed_up"], ["message", "יותר מהר!"]] },
    { "when": "score_at", "n": 20, "do": [["win"]] }
  ]
}
```
`shape`, `speed`, `startLength` and `walls` always have these values today: the device doesn't read them (`snake-rules.md` §2).

## Additions for the device player (player-1)
- **`id`** is `"g-"` + FNV-1a (base 36, 8 characters) of `"<project>:<title>"`. Sending the same game again keeps the id, so the device replaces its card (the card shows "עודכן"); a new name makes a new card.
- **`img`** (optional): the device has no Hebrew font, so the platform draws the texts: `img.title` and `img.msg["<message text>"]`, each `{w, h, d}`: a 1-bit image, rows top to bottom, each row padded to whole bytes, most significant bit = leftmost pixel, `d` in base64. Title 30 px, messages 26 px, at most 760 px wide. The device keeps up to **10 different message texts** per game; more are not shown.
- **Whack-a-Mole `design.play`**: `{time, lives, peekers, specials, doublePeek}`, the mission's settings: is there a clock, are there lives, peekers, gold and bombs, double peekers.
