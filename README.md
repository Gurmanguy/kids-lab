# Kids Lab (סדנת הבונים)

A platform where kids aged 8–12 learn to code and to work with AI by building real games with rules, then send those games to a 5″ handheld screen (Biti OS).

**Open the system:** `platform/index.html` in Chrome. `#lv=3` opens mission 3; `#selftest` runs the full QA.

## The repo
| Path | What |
|---|---|
| `platform/index.html` | **The system**: the platform design, working (3 games, 25 missions, send to the screen, self-test QA) |
| `platform/archive/` | Older versions, kept unchanged for reference (`builder.html` v2, `prototype.html` v1) |
| `device/` | The screen's software: `player/` is the real one; the rest are test and showcase apps |
| `flash/` | The page that updates a screen from the browser, with the released version |
| `tools/` | QA, parity and release scripts. `emulator.html` is an early model of the device (before the screen arrived), kept for reference |
| `contracts/` | What the platform and the device agree on: game file format, USB protocol, device profile, symbols, each game's rules |
| `projects/snake/` | Snake: QA log and freezes, old-vs-new map, feature plans |
| `projects/whack-a-mole/` | Whack-a-Mole: QA log and freezes, the original plan |
| `design/` | The design system: tokens, icons, components (synced to the Design System artifact) |
| `docs/` | The plan (`00-ACTIONS.md`), architecture, device limits, guidelines, the **QA standard** (`QA.md`), UX (`ux.md`) |
| `research/` | Research report (`report.md`) and its notes |

## Where to start
1. `docs/00-ACTIONS.md`: the plan and decisions
2. `docs/QA.md`: the QA standard every piece of content passes
3. `contracts/README.md`: the platform ↔ device contracts
4. `docs/04-ARCHITECTURE.md`, `docs/01-DEVICE-CONSTRAINTS.md`, `docs/02-GUIDELINES.md`, `docs/03-DESIGN-SYSTEM.md`

## Status
- Three games in the system: **Whack-a-Mole** (the first project, 8 missions), **Snake** (8) and **the jumping bird** (9). `#w=N` / `#lv=N` open a Whack-a-Mole / Snake mission.
- QA: 2653/2653 for the whole platform (Dec 16, 2026). Logs: `projects/*/QA-log.md`.
- Hardware: the Waveshare ESP32-S3-Touch-LCD-5 (800×480, touch) is here, measured, and runs all three games. The screen's numbers live in `contracts/device-profile.json`.

## Sharing: the live site (GitHub Pages)
The repo is served at **https://gurmanguy.github.io/kids-lab/** (home page with two buttons), updated a minute or two after every push.
- **Platform:** `https://gurmanguy.github.io/kids-lab/platform/`. Chrome or Edge on a computer (Web Serial needs https, which Pages gives).
- **Updating a screen's software:** `https://gurmanguy.github.io/kids-lab/flash/`. ESP Web Tools flashes the device from the browser; no Arduino install. The games on the SD card stay.
- **Releasing a new device version:** `bash tools/release_firmware.sh`, then commit and push (`flash/`). The flashing page shows the version (date · commit).
- One-time setup (repo owner): GitHub → the repo → Settings → Pages → "Deploy from a branch" → branch `main`, folder `/ (root)` → Save.
- The repo is public: anyone can see and copy it, but only the owner and invited collaborators can push or merge.

