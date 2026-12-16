# Kids Lab UX: how a lesson should feel

> A list of ideas. "Send to the screen" (idea 6) is built, at the end of each game.

The look is close. This is about **how it works for a kid in a 45-minute lesson**. Every point is tied to the research (`research/report.md`) or to something we saw while testing.

## The 5 UX rules
1. **One mission, one idea on screen.** What the mission works on is open and bright. Everything else is quiet (minimized, dimmed), never gone. *(ScratchJr's ~30 blocks; Code.org: 6–10 blocks per task; "flat menus work up to about 10")*
2. **The flow is the lesson: Predict → Run → Investigate → Modify → Make.** The screen should always make clear which step the kid is on and what the next step is. *(PRIMM, Use–Modify–Create)*
3. **Cause and effect you can see.** When something happens in the game, the kid sees which rule did it, and what changed in memory. *(Kodu: light the row that fired; the value watcher that replaces the old value)*
4. **Help that grows, never answers handed out.** First a nudge, then where, then exactly what. *(Tynker's escalating hints; our C12 rule)*
5. **Same words everywhere, few words.** The mission, Biti, the goal and the tile say the same thing. Icons first. *(Hopscotch's "Leave/Draw a trail" confusion)*

## What we have vs. what's missing

| Rule | Already working | Missing (proposal) |
|---|---|---|
| 1 Focus | Only this mission's tiles in the panel; "new" border; goal card intro | ✅ **Done now:** phases the mission doesn't work on are minimized to one line (icons + "4 כללים"), open with a click, still run, still in the code view. **Next:** while dragging, the right phase glows and the others fade |
| 2 Flow | Predict card locks Run; win line; next button | **A step strip** in Biti's bubble: `נחש · הרץ · תקן · בדוק` with the current step lit. After the win: **"שנה משהו משלך"** (an optional Make challenge, e.g. "change the speed") and **"שלח למסך"** |
| 3 Cause → effect | Yellow outline on the rule that fired; phase number lights; memory shows "was" | **"What happened" line** under the screen in step mode: `צעד 12: הראש נגע באוכל → נקודות +1, הגוף גדל`. A small sparkle on the board where it happened |
| 4 Help | One hint, one concept, nudges on known mistakes | **3-level hint:** 1) a question ("מה קורה כשהראש נוגע באוכל?"), 2) where (the phase glows), 3) a **ghost tile** in the exact spot to drag over. Hint level counts for the teacher |
| 5 Words | One word per idea, Hebrew, arrows as icons | Read every line aloud once with a kid; cut anything over one line in Biti's bubble |

## More ideas, by priority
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
