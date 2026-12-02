---
alwaysApply: true
---

## Project Overview

This repo is an npm workspaces monorepo of Pebble smartwatch projects written in C using the Pebble SDK. Each top-level project folder is a workspace and a standalone Pebble project with its own `package.json`, `wscript`, `src/`, `node_modules/` and `build/`:

- `watchface/`: the "Day dots" watchface (C, plus TypeScript PebbleKit JS built with pkts).
- `app/`: the "Day app" companion watchapp (same setup as `watchface/`).

Shared at the repo root: these instructions (`AGENTS.md`, included by `CLAUDE.md`), the workspaces `package.json`, the single `package-lock.json`, `.npmrc`, `.clang-format`, `.vscode/`, `.gitignore`, `tools/qemu` (the emulator wrapper) and `tools/svg2png` (renders SVG icons into PNG resources at build time).

**npm:** run `npm install` at the root only; it installs every workspace. Add a dependency to one project with `npm install <pkg> -w <project>`. Never create a per-project `package-lock.json`. Root scripts: `npm run watchface` / `npm run app` (DEV build, install on emery with the wrapper, stream logs; stop with Ctrl-C or wrap in `timeout`), `npm run build` (pkts in every workspace), `npm run format`. `.npmrc` sets `install-strategy=nested` on purpose: pkts must be installed inside each project's `node_modules`. If it is hoisted to the root, pkts' TypeScript step skips its own `lib/fetch.ts` and the `fetch` polyfill silently drops out of the bundle. Don't remove it.

**Run `pebble` commands from inside the project folder** (e.g. `cd watchface`), not from the repo root. Paths below such as `src/c/main.c`, `package.json` and `wscript` are relative to the project folder.

If the `pebble` skill is available (Claude Code), use it for C module style (opaque types, init/deinit, handlers), PebbleKit JS in TypeScript with pkts, the emulator (the `tools/qemu` wrapper, capturing the window) and icons (`tools/svg2png`, menu icon sizes, recolouring).

## Supported Platforms

The app targets multiple Pebble watch models:
- aplite (Pebble classic)
- basalt (Pebble Time)
- chalk (Pebble Time Round)
- diorite (Pebble 2)
- emery (Pebble Time 2)
- flint (Pebble 2 Duo)
- gabbro (Pebble Round 2)

Alloy (embedded JavaScript) projects run on emery and gabbro only.

## Commands

```bash
# Build the app for all platforms (development build, see "Dev builds" below)
DEV=1 pebble build

# Clean build artifacts
pebble clean

# Install the app on specific emulator
pebble install --emulator basalt

# Screenshot the running emulator
pebble screenshot --scale 6 --no-open screenshot.png
```

If you need more information on the `pebble` command or a sub-command, append `--help`.

### Dev builds

Always build with `DEV=1 pebble build` during development. `wscript` reads the `DEV` environment variable in `configure()` and adds a `DEV` C define, and dev-only code is wrapped in `#ifdef DEV` (e.g. `light_enable(true)` in `src/c/main.c`, which keeps the emulator backlight on). `configure` reruns on every build, so a plain `pebble build` drops the define. Leave out `DEV=1` only for a release build.

## Verify your work

After every change, build, install, look at the result and read the logs. Do not stop at a successful build.

```bash
cd watchface                              # or whichever project you changed
DEV=1 pebble build
pebble install --emulator emery --logs   # streams APP_LOG output; Ctrl-C once the app is up
pebble screenshot --scale 6 --no-open screenshot.png   # then view screenshot.png
pebble emu-button click select                          # drive the app
pebble screenshot --scale 6 --no-open screenshot.png   # check the new state
```

`pebble logs --emulator emery` streams until Ctrl-C, so run it in a second terminal or in the background while you interact with the app, and stop it before moving on.

Only keep a connection open (`pebble logs`, `--logs`) while you actually need its output. On a physical watch (`--phone` / `--cloudpebble`), an open log stream keeps Bluetooth active and drains the battery of the watch and phone. Leave out `--logs` when you only need to install, and stop any log stream as soon as you have what you need.

Repeat with `--emulator <platform>` for each platform in `targetPlatforms` in the project's package.json. Round displays (chalk, gabbro) and the smaller aplite/diorite screens need their own check.

### Headless Environments

If you're running in an environment without a window server (e.g., headless Linux, Docker, CI), you must add `--vnc` to **all commands that interact with the emulator**. This includes app installs, screenshots, button presses, and any `emu-*` commands:

```bash
pebble install --emulator basalt --vnc
pebble screenshot --vnc --scale 6 --no-open screenshot.png
pebble emu-button --emulator basalt --vnc click select
```

The `--vnc` flag enables a VNC-based display backend that doesn't require X11.

## Project Structure

```
AGENTS.md, CLAUDE.md   - shared agent instructions
.clang-format          - shared C formatting
tools/qemu             - emulator wrapper (sharp 2x window on macOS); see README.md
tools/svg2png          - renders resources/icons/<name>_<px>.svg into PNGs at build time; see README.md
watchface/             - watchface project
  package.json         - Pebble metadata (UUID, platforms, message keys) and npm scripts
  wscript              - build rules (DEV define, runs pkts, bundles src/ts-build)
  tsconfig.json        - TypeScript config (extends pkts)
  src/c/               - C sources
  src/ts/              - PebbleKit JS in TypeScript (compiled by pkts into src/ts-build/)
app/                   - companion watchapp project, same layout as watchface/
```

New projects go next to `watchface/` and follow the same layout. Add them to `workspaces` in the root `package.json` (plus a root script like `"<name>": "npm run emulator -w <name>"`), then run `npm install` at the root. Their `npm run emulator` script should set `PEBBLE_QEMU_PATH=../tools/qemu`.

## Configuration

Whether a project is a watchface or an app is set by `pebble.watchapp.watchface` in its `package.json` (`true` for `watchface/`, `false` for `app/`).

## Architecture

The C code is split into modules with opaque types (`<Name>Ref`, `<name>_init` / `<name>_deinit`, handlers with a `void *context`). See the `pebble` skill for the conventions. In `watchface/`:

1. `main.c` creates the `App`, runs the event loop and destroys it.
2. `app.c` owns every module and connects their handlers.
3. `ui.c` owns the window and the UI components (`ui_dots`, `ui_clock`).
4. Service and state modules: `ticker` (minute ticks), `interval` (1 s timer), `messages` (AppMessage) and `start` (persisted start time from the phone).

`app/` follows the same structure: `main.c`, `app.c` (currently owns one window via `window.c`, holding the `ui_actions` menu; each row is a `ui_action_confirm` that asks for confirmation in its own `ui_action_bar` window) and `util.h` / `util.c`.

## SDK Documentation

The full Pebble SDK documentation is available at https://developer.repebble.com.

An index of every page is at https://developer.repebble.com/llms.txt. Use it to discover what's available. Every page also has a Markdown version: append `.md` to any documentation URL to fetch plain Markdown instead of HTML (e.g. `https://developer.repebble.com/guides/events-and-services/buttons.md`). Prefer the `.md` form when reading docs.

Main Categories:
- Tutorials - Step-by-step learning (C watchface tutorial in 5 parts, advanced topics)
- Developer Guides - Comprehensive reference organized by topic

Key Sections:
- App Resources - Images, fonts, vector graphics, 256 resource limit
- User Interfaces - Layer hierarchy, TextLayer, MenuLayer, round vs rectangular displays
- Events & Services - Buttons, accelerometer, compass, health data, background workers
- Communication - Bluetooth AppMessage, PebbleKit JS/Android/iOS integration
- Graphics & Animations - Drawing APIs, property animations, vector graphics
- Debugging - App logs, GDB, common errors and solutions
- Best Practices - Multi-platform support, battery conservation, modular architecture
- Design & Interaction - Glance-first design, one-click actions, platform guidelines
- App Store Publishing - Submission requirements, assets, analytics

Key Entry Points:
- https://developer.repebble.com/tutorials/watchface-tutorial/part1 - C development start
- https://developer.repebble.com/guides/events-and-services/buttons - Button handling
- https://developer.repebble.com/guides/user-interfaces/layers - UI foundations

## Development Best Practices

- Whenever making changes, run `pebble screenshot --scale 6 --no-open screenshot.png` and view the screenshot to make sure it's what the user requested. If not, make more changes until it does what it's supposed to.

## Emulator Button Control

Control emulator buttons programmatically with `pebble emu-button`:

```bash
# Click a button (press and release)
pebble emu-button click select

# Long press (e.g., 2 seconds to exit app)
pebble emu-button click back --duration 2000

# Repeat clicks (e.g., scroll down 5 times)
pebble emu-button click down --repeat 5

# Faster repeat interval
pebble emu-button click up --repeat 3 --interval 100
```

**Actions:**
- `click` - Press then release (use `--duration` for long press)
- `push` - Hold button down (use `release` to let go)
- `release` - Release all buttons

**Buttons:** `back`, `up`, `select`, `down`

**Best Practices:**
- Use `click` for normal navigation and selection
- Use `click --duration 2000` for long press (e.g., back button to exit)
- Use `--repeat` to scroll through menus instead of multiple commands
- After making UI changes, take a screenshot to verify the result

## AI Interaction Guidelines

- When given an image of a watchface to replicate, describe the target watchface in precise detail. Note every visual element present, as well as size, alignment, font weight, spacing, and location.

## AI Code Review Guidelines

- Once you think you've fulfilled the user's request, ask yourself if you see any issues with the current screenshot, and if there are any differences between the screenshot and the reference image or the user's description. If so, fix them.