# 00 · Action Plan

How we work: **waterfall for the foundations** (stages A–E, in order, each ending with a gate you approve), **then 1-week sprints**.
We build **one game at a time, end to end** (template → rules → course → device). **Snake goes first** (it is the furthest along) and proves the whole chain; then Whack-a-Mole, then Flappy. In the course, kids still meet them easiest first: Whack-a-Mole → Snake → Flappy.
No calendar dates. Tasks are sized for one evening.
Legend: `[ ]` open · `[x]` done · 🚦 gate (you approve before the next stage starts)

---

## Where we are
**Done**
- [x] Docs 00–04, logo and Biti SVGs
- [x] Research report: how kids learn to code, platform UIs, ML/AI for kids, course structure (`research/report.md`)
- [x] `platform/archive/builder.html`, version 2 of the prototype (`prototype.html` stays untouched as a reference):
  - Less text: tooltips, one-line missions, Biti under the game with concept, hint and more buttons
  - Predict before Run: a question tied to the Run button, checked against what really happened
  - Device-frame preview: 12×10 board, one D-pad cross (layout B), device palette, food icons
  - Actions panel; variables as tags; the goal as a mission card; compact game memory with the score starred
  - Side rail: stages (color and number), vertical progress tube with a gold finish, projects
  - Keeps playing after the goal; the board wraps around before walls are taught
  - No conditions inside conditions; bigger drop targets
  - Fits small laptops (1366×768)

**Decisions made**
| Topic | Decision |
|---|---|
| What runs on the device | Fixed, optimized game templates + the kid's settings + a limited rule table. Games can't be broken |
| Controls | Layout B: one D-pad cross beside a 12×10 board (480 px board + 320 px pad) |
| Class | 1 teacher, 10–25 kids aged 8–12, each with a Windows laptop and a screen. 45 min weekly, 10 months |
| POC audience | Smart 8–10 year olds; 3 projects, each built on the platform and sent to the screen |
| Language | Hebrew, RTL, addressing boys |
| Accounts | Username + password with a profile per kid (Google later) |
| Difficulty | Set per class or group, not chosen by the kid |
| Naming | The toolbox items are **Actions** (פעולות) |
| Hosting | Local for the POC is fine |
| **Order of actions (D4)** | Fixed phases run by the template, in every mission (the engine missions are rules too). Order inside a phase is taught once (Snake mission 8) |
| **Snake obstacles** | The kid paints up to 20 obstacle tiles in the design section; touching one does nothing unless the kid adds a rule |
| **AI in the POC (D1)** | **Minimal.** No generative AI: no prompts, no AI services, no server. The Snake 'AI design' level becomes 'the snake learns from you' (local learning from examples); the prompt-builder course leaves the POC |
| **ML unit (D3)** | Kept small: one closing activity on Flappy, a bird that learns from the kid's own play, then plays by itself on the screen next to the kid's rules-brain bird. Reward-based learning and generative AI wait for the full course |
| **Games (D2)** | **Whack-a-Mole → Snake → Flappy bird**, easiest first. Touch: tap a tile, swipe on the board, tap to flap. Flappy is the base for the ML unit |

## Open decisions (you lead, Stage A)
- [x] **D1 AI**: minimal in the POC, no generative AI (decided)
- [x] **D2 Games**: Whack-a-Mole → Snake → Flappy bird (decided)
- [x] **D3 ML unit**: one small closing activity on Flappy (learns from my play); the rest later (decided)
- [x] **D4 Order of actions**: fixed phases everywhere; the engine missions are taught with rules, not x/y slots (decided, updated)
- [x] **D5 Star**: the star means score only; it's not a food (decided)
- [ ] **D6 Teacher view**: in the POC or later?

---

## Stage A · Decisions and scope
**You:** lead discussions D1–D6 (one per evening is fine)
**Claude:** a one-page summary per decision with options and a recommendation; record each result here
- [x] 🚦 **Gate A:** D1–D3 decided (D4–D6 wait for the Snake sprint and later)

## Stage B · Contracts (what the platform and the device agree on)
**Claude**
- [x] Device profile v1 (`contracts/device-profile.json`), draft: 12×10, layout B, limits, palette
- [x] Game file format v1 (`contracts/game-format.md`), draft: shape, validation, versions
- [x] Rule menu for **Snake** (`contracts/snake-rules.md` v0.2), draft: WHEN/DO, obstacles, fixed phases, exact step algorithm, fingerprint
- [x] Symbol dictionary (`contracts/symbols.md`), draft
- [x] USB protocol draft (`contracts/usb-protocol.md`): hello, list, put, chunk, done, delete; save only on the still "receiving" screen
- [x] **Virtual device** (`tools/emulator.html`): runs a game file exactly as the contracts say, on a hardware model (refresh, memory bandwidth, draw cost, storage, USB); smooth/tight/choppy verdict, stress test for future content, save-while-drawing demo, sending and opening times, determinism check, fingerprints
- [x] Finding: lock game steps to screen refreshes (no judder); recorded in `snake-rules.md` §10.5
- [ ] 🚦 **Gate B:** you approve the contracts (read-through, ~30 min)

## Stage C · Engine and rule rows (platform)
**Claude**
- [ ] Grid engine with no UI: integers only, seeded random, fixed step order
- [ ] **Snake template** on the engine (movement, body, food, walls or wrap-around)
- [ ] WHEN → DO rule-row editor, in the builder's look and layout
- [ ] Step mode that runs one action at a time, with numbered actions in the loop
- [ ] Constraint checker against the device profile
- [ ] **Snake course on rule rows**, with the content fixes: order of actions (D4), level 5 body
- [ ] Reference solution per level + an automated "every level passes" check
- [ ] 🚦 **Gate C:** you play Snake start to finish and approve the design

## Stage D · Device Day 1 (as soon as the screen arrives; can run alongside B or C)
**Claude (before it arrives):** test firmware + a flash-from-Chrome page (no installs)
**You (about 2 hours):** run the checklist in `01-DEVICE-CONSTRAINTS.md` §7, plus:
- [x] Screen, touch, smoothness, draw speed, USB echo
- [x] **Save-while-drawing test:** write a 16 KB file while the screen animates, to flash vs the SD card. (Flash writes can make RGB screens glitch.)
- [x] **Flappy load test:** 2 pipes moving one column per step (~25–30 tiles redrawn per step) at 4, 6 and 8 steps per second. Is it smooth?
- [ ] Measure the virtual device's model values (tile draw, full redraw, text, PSRAM bandwidth, storage read, flash stall) and type them in
- [ ] Send photos and results
- [x] 🚦 **Gate D (passed Dec 15, 2026: SD card, 39 Hz, 5 touch points, tiles drawn once after vsync):** hardware report; device profile updated with real numbers; flash or SD chosen for storing games

## Stage E · Device player 0.1
**Claude**
- [ ] Screens: boot, menu, my games, game, receive
- [ ] Snake template in C++, reading the same game file
- [ ] Input: D-pad and swipe, input queue of 2
- [ ] Receive a game over USB and store it
**You:** flash each build and report
- [ ] 🚦 **Gate E:** a Snake game built on the platform is sent and plays on the screen

---

## Then: 1-week sprints
**Rhythm:** at the start of the week you pick from the backlog; Claude builds during the week; at the weekend you try it and send notes (a screenshot + one sentence each). Every sprint ends with something you can click.

**Backlog** (top = next)
1. **Whack-a-Mole, end to end:** rule menu, template, course (the kids' first project), C++ template, tap-a-tile input
2. Accounts: username/password and kid profiles; saved work per kid
3. **Flappy bird, end to end:** rule menu, template, course, C++ template, tap-to-flap
4. **ML on Flappy** (per D3, kept small): the bird learns from my play and plays on the screen
5. Remove from the POC: the prompt-builder course (the Snake AI level is now 'the snake learns from you')
6. Golden tests: the same game, input and seed give the same result in JS and C++
7. Teacher view (per D6)
8. Kid tests: 2–3 kids, fixed script
9. Pilot with a class, then a go / no-go for 15 units
10. Classroom prep: batteries, cases, teacher guide

## Content issues found so far (for the Snake sprint)
- Level 5 (body): order of actions is critical and hard to see; still not passing in your run
- Conditions inside conditions are blocked for now; revisit with rule rows
- Level 4 (eating): the snake doesn't grow yet; Biti explains, but kids may still expect it
- Too many new actions in some levels (design 8, first engine level 6); target 1–3
