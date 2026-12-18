# The 2.0 world file (template "world")

What the studio (`studio/`) sends to the screen. Built by `studio/file.js` (`buildWorldFile`), checked on both sides (`checkWorldFile`, `device/player/game.h`).

```json
{ "formatVersion": 1, "template": "world", "templateVersion": 1,
  "id": "w-…", "title": "העולם שלי", "seed": 2026, "vars": 2,
  "program": { "handlers": [ { "ev": "start|step|every|swipe|tap|touch", "n": 1, "a": "player", "b": "food", "body": [ … ] } ] },
  "art": { "player": "<base64 of 144 RGB565, little end first; 0xF81F = empty>" },
  "img": { "title": {"w","h","d"}, "text": [ {"w","h","d"} ] } }
```

- **Program:** the engine's tree (`studio/engine.js`). Variables are by number (`{"op":"var","i":0}`, `setVar`/`changeVar` with `i`), in the order they first appear. Texts are by number (`{"op":"text","i":0}`), and each has a 1-bit picture in `img.text` (the screen has no Hebrew font).
- **Statements:** `bg create createRand dir forward goRand remove tail setXY changeXY speed score lives setVar changeVar say over win if repeat while`.
- **Values:** `num bool text join var score lives count rand arith cmp and or not touching posX posY tapX tapY`.
- **Limits:** 48 KB, 32 handlers, 900 blocks, 16 variables, 16 texts.
- **The same steps on both sides:** `device/player/world_eng.h` is a line-by-line port. The fingerprint (`stateKey`, all ASCII) must match: the check page (`studio/check.html`) compares them on a real screen.

## The live link (USB, one JSON line each)
| From | Message | Meaning |
|---|---|---|
| studio | `put {live:true}` … `done` | save and show at once: no receive screens; the world restarts with "עודכן מהפלטפורמה" |
| studio | `ping` → `pong {screen, id}` | every 2 s: the green dot on both sides |
| studio | `draw {id, kind}` → `drawing` | open drawing mode on the screen for that sprite |
| studio | `artq {id}` → `arts {art}` | the drawings the screen has (after drawing while the studio was away; the screen's wins) |
| screen | `art {id, kind, i, c}` | one cell drawn on the screen (c = RGB565; 0xF81F = erased) |
| studio | `sim {id, inputs, every}` → `simr {hashes, key}` | the check page: `inputs` is `.` (nothing), `u d l r` (a swipe), `t` + 3 digits (a tap on tile y*20+x) |
