# 00 · Action Plan

Who does what, by phase and date.
Legend: `[ ]` open · `[x]` done · 🎨 design approval · 🔒 freeze · 🚦 go / no-go decision

Assumes work starts **Dec 1, 2026** and the board arrives **Dec 12–20**.

---

## Status at a glance
| # | Phase | Dates | Gate at the end |
|---|---|---|---|
| 0 | Foundations | Dec 1–7 | — |
| 1 | Generic engine | Dec 4–14 | 🎨 Design approval #1 · **Dec 12** (fixes by Dec 16) |
| — | Board arrives: Day-1 hardware tests | ~Dec 12–20 | Hardware report |
| 2 | Content (3 games) | Dec 15 – Jan 4 | 🎨 Content approval #2 · **Dec 28** (fixes by Jan 4) |
| 3 | Test & complete the platform | Jan 5–18 | 🔒 Platform freeze 1.0 · **Jan 18** |
| 4 | Device OS architecture (parallel to 3) | Jan 5–11 | ✅ Architecture approval · **Jan 12** |
| 5 | Biti OS 0.1 (menu, my games, player) | Jan 12–25 | 🎨 Device design approval #3 · **Jan 25** (fixes by Feb 1) |
| 6 | Biti OS 0.2 (send over USB) | Jan 26 – Feb 8 | End-to-end transfer works |
| 7 | Pilot with kids | Feb 9–22 | 🚦 Go / no-go for 15 units · **Feb 22** |
| 8 | Classroom prep | March | Ready for the course |

---

## Prerequisites (owner: you, by Dec 3)
- [ ] **P1** Create a new GitHub repo (e.g. `kids-lab`) and connect it to the session
- [ ] **P2** Choose the Snake control layout: **A** split buttons on both sides / **B** one-side D-pad
- [ ] **P3** Confirm the 3 games: Snake · Catch the Fruit · Whack-a-Mole
- [ ] **P4** Chrome or Edge on the computer, and a USB-C **data** cable
- [ ] **P5** Recruit 2–3 kids aged 10–12 for testing (by Jan 5)

---

## Phase 0 · Foundations (Dec 1–7)
**Claude**
- [ ] Move the prototype (`platform-prototype.html`) into the repo with a clean folder structure
- [ ] Commit docs 00–04 under `docs/`
- [ ] Draft the **5 contracts** (see `04-ARCHITECTURE.md`)
- [ ] Draw the first **icon set** (~30 icons, 32×32, device palette only)
- [ ] Finalize the **logo** and **Biti** as SVG

**You**
- [ ] Review `01-DEVICE-CONSTRAINTS.md` and `02-GUIDELINES.md`
- [ ] Review the visual direction in `03-DESIGN-SYSTEM.md`

## Phase 1 · Generic engine (Dec 4–14)
**Claude**
- [ ] **Generic grid engine**: world, entities, variables, events, actions. No UI inside
- [ ] **Seeded random** (PRNG) instead of `Math.random`
- [ ] Port the Snake course to the new engine (all levels still pass)
- [ ] **Device preview** at 800×480 with the touch controls chosen in P2
- [ ] **Constraint checker** that warns using the device profile
- [ ] Replace emoji with icons from the set
- [ ] **Symbol dictionary**: one fixed symbol per game idea (score = star, lives = heart, time = clock...), used the same way on the platform and the device (`03-DESIGN-SYSTEM.md` §6.1)
- [ ] **Prepare Day-1 code**: hello world, touch test, draw-speed test, USB echo test, step-by-step flashing guide

**You**
- [ ] 🎨 **Dec 12 · Design approval #1**: device preview, icons, buttons, layout
- [ ] Send notes by Dec 13

**Claude**
- [ ] Fixes by **Dec 16**

## Day 1 · The board arrives (~Dec 12–20)
**You** (about 2 hours, following `01-DEVICE-CONSTRAINTS.md` §7)
- [ ] Waveshare demo runs: screen and touch work
- [ ] Smoothness: scrolling, flicker
- [ ] Computer detects the board (COM port / serial port)
- [ ] Flash our hello world
- [ ] Touch test: dot appears exactly under the finger
- [ ] Draw-speed test
- [ ] USB echo test
- [ ] Send photos and results

**Claude**
- [ ] Update the device profile with the measured values
- [ ] Fix settings if anything failed

## Phase 2 · Content (Dec 15 – Jan 4)
**Claude**
- [ ] **Content authoring guide** + level template (data file)
- [ ] **Catch the Fruit** course (6–7 levels)
- [ ] **Whack-a-Mole** course (6–7 levels)
- [ ] Polish the **Snake** course on the new engine
- [ ] Automated check: every level passes with its reference solution

**You**
- [ ] 🎨 **Dec 28 · Content approval #2**: play all 3 courses start to finish

**Claude**
- [ ] Fixes by **Jan 4**

## Phase 3 · Test & complete (Jan 5–18)
**Claude**
- [ ] Kid test script (what to ask, what to note)
- [ ] **Golden tests**: 20 games × fixed input sequence × fixed seed, each producing a state fingerprint
- [ ] Fixes and polish

**You**
- [ ] Run tests with 2–3 kids and report
- [ ] 🔒 **Jan 18 · Platform freeze 1.0**

## Phase 4 · Device OS architecture (Jan 5–11, parallel to Phase 3)
**Claude**
- [ ] Detailed Biti OS architecture (tasks, memory, screens, player, USB)

**You**
- [ ] ✅ **Jan 12 · Architecture approval**

## Phase 5 · Biti OS 0.1 (Jan 12–25)
**Claude**
- [ ] Screens: boot, menu, my games, game
- [ ] C++ player + the 3 games built in
- [ ] Input service: buttons, swipe, tap, input queue of 2

**You**
- [ ] Flash each build and report
- [ ] 🎨 **Jan 25 · Device design approval #3** ("in-hand" test)

**Claude**
- [ ] Fixes by **Feb 1**

## Phase 6 · Biti OS 0.2: send over USB (Jan 26 – Feb 8)
**Claude**
- [ ] USB protocol on both sides
- [ ] Save, list, delete games
- [ ] Golden tests: device vs browser

**You**
- [ ] Test sending end to end

## Phase 7 · Pilot (Feb 9–22)
- [ ] (You) Kids build, send, and play
- [ ] (Claude) Fixes during the pilot
- [ ] 🚦 **Feb 22 · Go / no-go**: order 15 units? battery? case?

## Phase 8 · Classroom prep (March)
- [ ] Batteries, cases, classroom kit, teacher guide
