# Kids Lab (סדנת הבונים)

A platform where kids aged 8–12 learn to code and to work with AI by building real games with rules, then send those games to a 5″ handheld screen (Biti OS).

**Open the system:** `platform/index.html` in Chrome. `#lv=3` opens mission 3; `#selftest` runs the full QA.

## The repo
| Path | What |
|---|---|
| `platform/index.html` | **The system**: the platform design, working (Snake: 9 missions, arenas, send to the screen, self-test QA) |
| `platform/archive/` | Older versions, kept unchanged for reference (`builder.html` v2, `prototype.html` v1) |
| `tools/emulator.html` | The virtual device: runs a game file on a model of the real hardware |
| `contracts/` | What the platform and the device agree on: game file format, USB protocol, device profile, symbols, each game's rules |
| `projects/snake/` | Snake: QA log and freezes, old-vs-new map, feature plans |
| `projects/whack-a-mole/` | Whack-a-Mole: the plan |
| `design/` | The design system: tokens, icons, components (synced to the Design System artifact) |
| `docs/` | The plan (`00-ACTIONS.md`), architecture, device limits, guidelines, the **QA standard** (`QA.md`), UX (`ux.md`) |
| `research/` | Research report (`report.md`) and its notes |

## Where to start
1. `docs/00-ACTIONS.md`: the plan and decisions
2. `docs/QA.md`: the QA standard every piece of content passes
3. `contracts/README.md`: the platform ↔ device contracts
4. `docs/04-ARCHITECTURE.md`, `docs/01-DEVICE-CONSTRAINTS.md`, `docs/02-GUIDELINES.md`, `docs/03-DESIGN-SYSTEM.md`

## Status
- Two projects in the system: **Whack-a-Mole** (first project, 8 missions) and **Snake** (9 missions). `#w=N` / `#lv=N` open a mission.
- Frozen: `whack-freeze-1` (QA 1596/1596 for the whole platform). Logs: `projects/*/QA-log.md`.
- Hardware: Waveshare ESP32-S3-Touch-LCD-5 (800×480, touch) on its way; the USB fallback decision waits for it.
