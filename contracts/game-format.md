# Game file format v1 (draft for review)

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
| `template` | string | `snake` (later `whack`, `flappy`). The device rejects a template it doesn't have |
| `templateVersion` | integer | Version of that template's rule menu (`snake-rules.md`). A higher version than the device has is rejected |
| `id` | string | Up to 12 characters, `[a-z0-9-]`. Made by the platform; sending the same id again replaces the game |
| `title` | string | 1–20 characters. Shown in "My games" and the top bar |
| `seed` | integer | 1 to 4294967295. Same seed = same food order |
| `design` | object | Per template. For Snake: `snake-rules.md` §2 |
| `rules` | array | Per template. For Snake: `snake-rules.md` §4–5, up to 24 |

**No personal data**: no name, no class, no date in the file. (Kids' names stay on the platform.)

## 2. A rule
```json
{ "when": "touch_food", "if": ["score_ge", 10], "do": [["score_add", 1], ["grow", 1], ["food_new"]] }
```
- `when`: one trigger id. Triggers with a number carry it as `"n"`: `{ "when": "every_n", "n": 10, ... }`
- `if` (optional): one condition, `[id, number]`
- `do`: 1–3 actions; each is `[id]` or `[id, number]` or, for `message`, `["message", "text"]`

## 3. Validation (same checks on the platform and the device)
A file is **valid** only if all of these hold. Otherwise the platform won't send it, and the device refuses it with a friendly screen ("המשחק הזה חדש מדי למסך" for an unknown version, "משהו במשחק לא תקין" for anything else).
1. It parses as JSON and is at most **16,384 bytes**.
2. `formatVersion`, `template` and `templateVersion` are known.
3. Every field has the right type and is inside its range (texts by length in characters).
4. Every `when`, `if` and `do` id exists in the template's rule menu, with the right kind of value.
5. Limits: rules ≤ 24, actions per rule 1–3, one condition, obstacles ≤ 20, none in the start zone.
6. Unknown extra fields are **ignored** (so newer platforms can add optional things).

## 4. Versions
- Adding an optional field: no version change.
- Adding a trigger or action: `templateVersion` + 1. Old devices refuse files that use it; files that don't use it stay at the old version.
- Changing what an existing id does: never. Make a new id instead.

## 5. Example: a complete Snake game
In this example the kid **added walls** (`walls: true`) and the rule that ends the game on a wall. By default walls are off and the snake comes out the other side.
```json
{
  "formatVersion": 1, "template": "snake", "templateVersion": 1,
  "id": "g-demo01", "title": "הנחש המהיר", "seed": 2026,
  "design": { "snakeColor": "cyan", "food": "apple", "shape": "round", "speed": 4, "startLength": 3, "walls": true,
              "obstacles": [[6,1],[6,2],[6,7],[6,8]] },
  "rules": [
    { "when": "press_up", "do": [["turn_up"]] },
    { "when": "press_down", "do": [["turn_down"]] },
    { "when": "press_left", "do": [["turn_left"]] },
    { "when": "press_right", "do": [["turn_right"]] },
    { "when": "touch_food", "do": [["score_add", 1], ["grow", 1], ["food_new"]] },
    { "when": "touch_wall", "do": [["game_over"]] },
    { "when": "touch_obstacle", "do": [["game_over"]] },
    { "when": "touch_body", "do": [["game_over"]] },
    { "when": "score_at", "n": 10, "do": [["speed_up"], ["message", "יותר מהר!"]] },
    { "when": "score_at", "n": 20, "do": [["win"]] }
  ]
}
```

## Additions for the device player (player-1)
- **`id`** is `"g-"` + FNV-1a (base 36, 8 characters) of `"<project>:<title>"`. Sending the same game again keeps the id, so the device replaces its card (the card shows "עודכן"); a new name makes a new card.
- **`img`** (optional): the device has no Hebrew font, so the platform draws the texts: `img.title` and `img.msg["<message text>"]`, each `{w, h, d}`: a 1-bit image, rows top to bottom, each row padded to whole bytes, most significant bit = leftmost pixel, `d` in base64. Title 30 px, messages 26 px, at most 760 px wide.
- **Whack-a-Mole `design.play`**: `{time, lives, peekers, specials, doublePeek}`, the mission's settings: is there a clock, are there lives, peekers, gold and bombs, double peekers.
