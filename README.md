# Kids Lab (סדנת הבונים)

A platform where kids aged 8–12 learn to code and to work with AI by building real games with blocks, then send those games to a 5″ handheld screen (Biti OS).

## Where to start
1. `docs/00-ACTIONS.md`: the plan, phases, dates, and who does what
2. `docs/04-ARCHITECTURE.md`: how the platform and the device fit together
3. `docs/01-DEVICE-CONSTRAINTS.md`: the hardware limits every piece of content must fit
4. `docs/02-GUIDELINES.md`: how we write content, UI, code, and tests
5. `docs/03-DESIGN-SYSTEM.md`: logo, Biti, colors, type, icons

## What's here
| Path | What |
|---|---|
| `docs/` | Project documents (English) |
| `docs/assets/` | Logo and Biti SVG files |
| `platform/prototype.html` | Current platform prototype. Single file, open it in Chrome |

## Current status
- Platform prototype: Snake course with 9 levels (design, build the engine, teach the snake, AI). Hebrew, RTL.
- Hardware: Waveshare ESP32-S3-Touch-LCD-5 (800×480, touch) ordered for the POC.
- Next: Phase 0 in `docs/00-ACTIONS.md`.

## Open decisions
- Snake control layout: A (split buttons on both sides) or B (one-side D-pad)
- Confirm the 3 sample games: Snake, Catch the Fruit, Whack-a-Mole
