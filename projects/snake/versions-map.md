# Snake: old version vs new version (map only, nothing decided)

> Written before Dec 15, 2026. Since then the new version's mission 9 ("the snake learns from you") was removed, so New has 8 missions.

**Old** = `platform/archive/builder.html` (the "x/y engine" course). **New** = `platform/index.html` (rules in fixed phases).
The idea on the table: keep **New as the easy version** and make an **advanced version** that brings back what Old taught.

## 1. Mission by mission

| # | Old: what the kid does | New: what the kid does | What's lost in New |
|---|---|---|---|
| 1 | Design with blocks: name, **story**, snake colors, food, **shape** (round / square / pixel) | Design card: name, 1 of 4 colors, 1 of 3 foods | Story, shape, more than one color |
| 2 | **"ראש שזז"**: the head stands still. Kid drags "שנה x ב-1" into "every step", so the head moves right. Goals: moved 3 times, reached the right edge (x = edge x) | Kid builds "when ↑ → turn up", "when ↓ → turn down". The snake already moves by itself | **The head is just numbers (x, y).** Moving = changing a variable. Rulers on the board count the columns |
| 3 | **"כיוון וחצים"**: a variable **direction** + 4 *if* rules ("if direction = up → change y by −1"), plus "when an arrow is pressed" | Kid builds ← and → rules. No U-turn | **Conditions (if) and a word variable (direction).** That up is y − 1 |
| 4 | **"אוכלים"**: an "if head is on the food" check is given; kid fills it: score +1, food in a random place. Concept: **comparing numbers** (x = food x and y = food y) | Kid builds "touch food → points +1, new food" | The comparison is hidden inside "touch food" |
| 5 | **"גוף לנחש"**: the body is a **list**. Each step adds the head; kid adds "if body length > length → delete the tail end", and "length +1" when eating | Kid adds "the body grows by 1", builds "points 5 → speed + message" | **Lists, push/pop, a comparison (>).** Why the snake "crawls" |
| 6 | **"סוף המשחק"**: walls are real. Kid writes 4 wall checks (x > edge x, x < 0, y > edge y, y < 0) + body check → game over | Kid builds "touch body → game over", "points 10 → win". **No walls** (the snake wraps around) | **Edges and boundaries (< 0, > edge).** Walls as rules |
| 7 | Autoplay. The engine is packed into "move one step" (concept: **function**). Brain: one rule given, kid adds the other 3 directions | Same idea: kid builds all 4 food-direction rules | The "function" idea (packing the engine) |
| 8 | Same as New: "danger ahead → turn safe" last in the brain (order) | Same | — |
| 9 | "AI design": type words (dragon, fire…), a fake AI picks colors | "The snake learns from you": real learning from your own play | (New is better here; Old's AI was not real) |

## 2. Things Old had that New doesn't

| Thing | Old | New |
|---|---|---|
| **Start position** | Block "start at (x, y)": the kid picks where the snake starts | Fixed at (2, 5) |
| **Where the food appears** | "Food in a random place" **or** "food at (x, y)" (kid picks) | Always random after eating; first one fixed |
| **x, y on the board** | Rulers + the head's row and column, **and the kid uses them in blocks** | Rulers are shown, but only to look at |
| **Edge x / edge y** | Variables the kid compares to | None |
| **Walls** | On; the kid builds them | Off (wrap around) |
| **Body as a list** | The kid builds push head / delete tail | Built in |
| **Variables the kid sets** | set / change any variable (x, y, length, score) | Only through actions (points +1, grows by 1) |
| **Compare block** | if A > / < / = B | Only fixed numbers (points reach 5/10/20) |
| **Main loop order** | Kid placed blocks in one loop (later: fixed slots, decided D4) | Fixed phases, the kid never orders them |
| **Predict** | 3 answers | 2 answers |

## 3. Things New has that Old didn't
- One way to build from mission 2 to 9 (when → then), the same on the device.
- Every mission continues from the last one (from now on).
- Goals checked from what the game did; Biti nudges on known mistakes; self-test QA.
- Real learning from examples in mission 9.
- Messages the kid writes; numbers the kid changes in the rule.

## 4. Possible shape of the two versions (for discussion)
- **Easy (New, now):** rules only, ready-made engine. Ages 8–9, or the first pass.
- **Advanced:** the same 9 missions, but missions 2–6 build the engine with x, y, direction, list and walls (Old's ideas), plus: start position, food at (x, y) or random, walls on. Missions 7–9 are the same in both.

**To decide together:** which rows of §1–§2 to bring back, and whether "advanced" is a separate course or a toggle per class (like the difficulty tier).
