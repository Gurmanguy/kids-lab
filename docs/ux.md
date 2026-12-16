# Kids Lab UX: one set of rules

> **Status: proposal, waiting for review by Guy and Ron.** It merges the five lesson rules of this repo with Ron's UX rules for games. Ron's part is based on the summary in his briefing of Dec 16, 2026, not on his full skill files, so it still needs a check against them.

Part 1 says how a **lesson** works for a kid in a 45-minute class. Part 2 says how every **game and screen** looks and reacts. Part 3 lists what the two sides still have to decide.

## Part 1 · The lesson (from Guy's side)
1. **One mission, one idea on screen.** What the mission works on is open and bright. Everything else is quiet (minimized, dimmed), never gone. *(ScratchJr's ~30 blocks; Code.org: 6–10 blocks per task; "flat menus work up to about 10")*
2. **The flow is the lesson: Predict → Run → Investigate → Modify → Make.** The screen should always make clear which step the kid is on and what the next step is. *(PRIMM, Use–Modify–Create)*
3. **Cause and effect you can see.** When something happens in the game, the kid sees which rule did it, and what changed in memory. *(Kodu: light the row that fired; the value watcher that replaces the old value)*
4. **Help that grows, never answers handed out.** First a nudge, then where, then exactly what. *(Tynker's escalating hints; our C12 rule)* Who gives the help, and whether Biti stays, is a separate open decision.
5. **Same words everywhere, few words.** The mission, Biti, the goal and the tile say the same thing. Icons first. *(Hopscotch's "Leave/Draw a trail" confusion)*

## Part 2 · The screen and touch (from Ron's side, fitted to our screen)
6. **Sizes are in millimetres, not pixels**, so they hold on any board.

| What | At least | On today's 5" screen | On a 4.3" screen with the same 800×480 |
|---|---|---|---|
| Anything a kid taps **during play** | 15 mm | 110 px | 128 px |
| **Menu** buttons | 10 mm | 75 px | 85 px |

   Both directions count, width and height. The touch area may be bigger than the drawn button.

7. **Every touch is answered at once.** The kid sees a sign in the next picture (about 26 ms), even when the game itself acts only on its next step.
8. **The same screens in every game, in the same order**, with the score, time and hearts always in the same place.
9. **Right to left.** Panels, text and menus are mirrored. **Game directions never are:** right is right.
10. **Never by color alone.** Anything that matters also differs in shape, icon or word, so color-blind kids can play.
11. **Things that matter stand out** from every background: the player, dangers and prizes are checked on each arena.

### Where today's screen misses these rules
| Rule | What | Today |
|---|---|---|
| 6 | Home (⌂), touch area | 64 × 46 px (about 9 × 6 mm) |
| 6 | Manage (ניהול) | 140 × 58 px: not tall enough |
| 6 | Delete, and the yes / cancel buttons | 90 × 66 and 180 × 64 px: not tall enough |
| 7 | Snake: a swipe shows nothing until the next step | Up to 0.4 seconds |

Whack-a-Mole's holes (200 × 146 px) and the bird (the whole board) pass rule 6.

## Part 3 · To decide together
| # | Question | Guy's side today | Ron's side | Suggestion |
|---|---|---|---|---|
| 1 | Where is the exit button? | Top left | Top right, at least 15 mm | Compare both in the mockup. A 15 mm button doesn't fit in the 40 px top bar, so show where the space comes from |
| 2 | How do we address the kid? | As a boy ("גרור") | Neutral ("נוגעים במסך") | Neutral: girls play too, and the rule blocks already read this way |
| 3 | One screen for the whole platform? | Tried in an early version; the feedback was that too much happened at once | Everything on one screen, like MakeCode | Test it as a prototype, showing only the current mission's 6–10 pieces and keeping the guess step |
| 4 | Which five screens? | Start, my games, game, end of game, receive | A standard set of five | Ron's side fills in its list |

### When this is approved
Update the places that still say 75 px for everything: `docs/01-DEVICE-CONSTRAINTS.md` §3, `contracts/device-profile.json`, check TT1 in `docs/QA.md` and in the platform, and `design/system/README.md`. Then turn this file into the UX skill.

## The lesson rules: what we have and what's missing

| Rule | Already working | Missing (proposal) |
|---|---|---|
| 1 Focus | Only this mission's tiles in the panel; "new" border; goal card intro | ✅ **Done now:** phases the mission doesn't work on are minimized to one line (icons + "4 כללים"), open with a click, still run, still in the code view. **Next:** while dragging, the right phase glows and the others fade |
| 2 Flow | Predict card locks Run; win line; next button | **A step strip** in Biti's bubble: `נחש · הרץ · תקן · בדוק` with the current step lit. After the win: **"שנה משהו משלך"** (an optional Make challenge, e.g. "change the speed") and **"שלח למסך"** |
| 3 Cause → effect | Yellow outline on the rule that fired; phase number lights; memory shows "was" | **"What happened" line** under the screen in step mode: `צעד 12: הראש נגע באוכל → נקודות +1, הגוף גדל`. A small sparkle on the board where it happened |
| 4 Help | One hint, one concept, nudges on known mistakes | **3-level hint:** 1) a question ("מה קורה כשהראש נוגע באוכל?"), 2) where (the phase glows), 3) a **ghost tile** in the exact spot to drag over. Hint level counts for the teacher |
| 5 Words | One word per idea, Hebrew, arrows as icons | Read every line aloud once with a kid; cut anything over one line in Biti's bubble |

## More lesson ideas, by priority
1. **Tap to place (no drag needed).** Tap a tile, then tap where it goes. Trackpads in classrooms make drag hard for 8-year-olds. *(Common classroom issue; not in our research)*
2. **Debug-It missions.** Every stage gets one broken game to fix ("the score doesn't reset, why?"). *(Harvard Creative Computing: Debug-It in every unit; Parsons puzzles)*
3. **A free-play sandbox after each stage.** All the tiles the kid has unlocked, no goals: the Make in Use–Modify–Create.
4. **First-time tour.** 3 short coach marks on mission 1: "here you build, here it runs, here Biti helps".
5. **Teacher tiers (Mild / Medium / Spicy)** per class: the same missions with fewer or more tiles and numbers. *(Research tiers by level of thinking, not age)*
6. **Send to the screen** as the reward after each stage, with "ready / got it" on the device. *(MakeCode pain points: keep sending one click)*

## My recommendation for the next step
Do **rule 2 (the step strip + Make challenge)** and **rule 4 (3-level hint with the ghost tile)** next. They change the lesson the most, and both are small. Then tap-to-place.

## QA for UX (general, every project)
- **F1 Focus:** only phases the mission doesn't work on are minimized; the ones it works on are open. *(added)*
- **P3 Nothing spills:** every tile stays inside its box and every rule inside the build area. *(added)*
- Planned with the ideas above: every hint level exists and the last one points at a real spot; the step strip always shows exactly one current step.
