# The jumping bird (הציפור הקופצת): rules and engine

A step is 0.05 s. Positions are integers in tenths of a board unit; the board is 200 × 110 units (the screen's 800 × 440 px, 1 unit = 4 px).
The platform (`flyEngineStep`) and the device (`device/player/fly_eng.h`) run the same steps; the parity test checks it.

## One step, in order
1. **tap** (`כשנוגעים במסך`): `tap`
2. **every** (`בכל צעד`): `every_step`
3. **move** (built in): `y += speed`; the ceiling and the ground stop the bird (speed 0). The bird never leaves the board.
4. **pipes** (built in, when the mission has pipes): pipes slide left by the pace; a new pipe every 76 units, its gap at most 26 units from the last one; `pass_pipe` once per pipe.
5. **touch**: `hit_pipe` (once per pipe), then `hit_coin` (the coin goes away), `hit_ground` (when the bird lands).
6. **time**: `every_n` (every N seconds).
7. **checks**: `score_at` (points reach N), `lives_at` (the last heart is lost).

## Actions
`gravity` (speed down by 2, up to 30), `flap` (speed = 22 up), `score_add` 1 or 5, `life_sub`, `faster` (pace +2, up to 20), `narrow` (gap −2 units, down to 36), `message`, `game_over`, `win`.

## Numbers
Bird radius 4 units at x = 50; pipes 18 units wide; gap 42 units; pace 16 to 20; a coin in 4 of 10 pipes (when the mission has coins).
Fairness (QA FA2): at every pace and gap a player who aims passes 40 pipes without touching one.

## The game file
`template: "fly"`, `design: {arena: sky|sunset|night|sea, character: bird|bee|robot, lives: 3, play: {pipes, coins, lives}}`.
