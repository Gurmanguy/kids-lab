# Feature plan: Race against Biti

**Status:** planned, not in the course. A first version was built and removed because **it wasn't clear that you're racing**: a purple ghost snake and a small score looked like an indication, not a race. The code is kept at git tag `snake-freeze-3` (`platform/index.html`).

## The idea
The kid's snake brain races Biti's snake brain on the same arena and the same food. Biti makes one mistake the kid has learned to avoid (for Snake: his safety rule is first in the brain, so the food rules override it). Winning the race proves the kid's brain is better, and shows **why**.

Research link: a **tournament of brains** is one of our takeaways ("teach AI as three readable snake brains … then a tournament").

## What we learned from the first version
- **Fairness has to be tuned and checked.** Race to 20: even the right brain won only 40–60% (a long snake gets trapped). **Race to 15: 70–90%, Biti's order 0%.** Keep a QA check for this.
- The race must end at an exact target (15), or a kid whose win rule says 20 "wins" a race to 15.
- One board with a ghost snake on top **doesn't read as a race**.

## What it needs to feel like a race
1. **A race screen, not a mission screen.** Two boards side by side (or the device split in two): "אתה" and "ביטי", each with its own snake and food, same arena and seed.
2. **A race track bar** above the boards, from 0 to 15, with both faces moving along it as they score. Who's ahead is visible at a glance.
3. **Before the race:** a "you vs. Biti" card showing both brains side by side, with Biti's mistake hinted ("ביטי בטוח שהסדר לא משנה").
4. **Start:** Biti jumps in with a checkered flag, then 3-2-1-צא! (built in the first version).
5. **During:** a short line when someone crashes ("ביטי נכנס בעמוד!"), then he restarts after 2 seconds, so the race stays alive.
6. **End:** a podium screen, a replay of the moment Biti crashed, and "הזז את הכלל ונסה שוב" if the kid lost.
7. **Best of 3.** One game is luck; 3 games is a real result.

## Where it goes in the course
- **Recommended:** an optional **challenge after mission 8** ("אתגר: נצח את ביטי"), and a **class tournament** at the end of the stage (every kid's brain vs. Biti, results on the board).
- Later projects reuse it: the jumping bird (whose bird flies further), Whack-a-Mole (who hits more).

## QA (general, for any race)
- **R1** both racers, the track bar and the scores are on screen; the opponent's brain is shown.
- **R2** the idea the race teaches decides it: the right answer wins most races (≥ 3 of 8 per arena) and more than the opponent's mistake.
- **R3** a race always ends (target reached, or both crashed and the timer ran out); no endless race.
- **R4** with the same seed and brains, the race result is always the same (fair replays).

## Open questions
- Two boards on the 5″ device, or the race only on the platform?
- Should Biti's level change (easy / hard Biti) per class tier?
