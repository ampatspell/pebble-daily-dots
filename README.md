# hello

Monorepo for a set of Pebble projects written in C with the Pebble SDK.

## Layout

```
package.json     npm workspaces root (watchface, app) and repo-wide scripts
package-lock.json  the one lockfile for every workspace
.npmrc           install-strategy=nested (see below)
watchface/       "Day dots" watchface (C + TypeScript PebbleKit JS via pkts)
app/             "Day app" companion watchapp (same setup)
tools/qemu       Emulator wrapper for a sharp 2x window on macOS (see below)
tools/svg2png    Renders SVG icons into PNG resources at build time (see below)
AGENTS.md        Instructions for coding agents, shared by every project
CLAUDE.md        Claude Code entry point (includes AGENTS.md)
.clang-format    C formatting, shared (clang-format finds it from any subfolder)
.vscode/         Editor settings for the whole repo
```

The repo is an npm workspaces monorepo. Each project folder is a workspace and
a standalone Pebble project with its own `package.json`, `wscript` and `build/`.

```sh
npm install             # once, at the root: installs every workspace
npm run watchface       # DEV build + install the watchface on emery (wrapper below), stream logs
npm run app             # same for the companion app
npm run build           # pkts build (TypeScript → PebbleKit JS) in every workspace
npm run format          # clang-format the C sources in every workspace
```

`pebble` commands run from inside a project folder (`cd watchface && DEV=1 pebble build`).
Workspace scripts can also be run from the root with `-w`, e.g.
`npm run emulator -w app`.

Add dependencies to a single project with `npm install <pkg> -w <project>`.

**Why `install-strategy=nested`:** pkts has to be installed inside each
project's `node_modules`. Its Rollup TypeScript step only compiles files under
the project folder. If pkts is hoisted to the root `node_modules`, its
`lib/fetch.ts` is left as raw TypeScript, and the `whatwg-fetch` polyfill pkts
injects is silently dropped from the bundle. With `nested`, each workspace gets
its own `node_modules`, while the lockfile and the commands stay at the root.

## Icons

`app/resources/icons/*.svg` (from [Lucide](https://lucide.dev)) are rendered into
PNG bitmap resources by [`tools/svg2png`](tools/svg2png) on every build: the
app's `wscript` runs `npm run icons`, which writes `resources/icons-build/`
(ignored by git). The file name sets the size: `sunrise_28.svg` becomes a 28×28
`sunrise_28.png`. Add each icon to `pebble.resources.media` in `app/package.json`
as a `bitmap` resource.

`tools/svg2png` is a symlink to `~/.claude/skills/pebble/svg2png` (python3,
standard library only). Unlike `tools/qemu`, the build needs it: on a machine
without that skill, replace the link with a copy of the script.

## Sharp emulator window (macOS, optional)

`pebble` always starts the emulator with QEMU's SDL display. On a Retina screen,
macOS stretches that window smoothly, so the watch pixels look blurry.
[`tools/qemu`](tools/qemu) is a wrapper around `qemu-pebble` that:

- switches to QEMU's Cocoa display with nearest-neighbour scaling, so pixels stay sharp;
- resizes the window to an exact zoom (2× by default, or `PEBBLE_QEMU_ZOOM`);
- releases Cocoa's mouse and keyboard grab (otherwise clicking the window sends
  ⌘Q and other shortcuts to the watch instead of macOS), and confirms Cocoa's
  "Are you sure you want to quit QEMU?" dialog, so ⌘Q quits straight away.

`tools/qemu` is a symlink to `~/.claude/skills/pebble/qemu`, the copy kept in a
personal Claude Code skill. On a machine without that skill the link is broken:
replace it with a copy of the script, or unset `PEBBLE_QEMU_PATH` to use the
stock emulator.

> **Note:** the `pebble` skill (which also holds the C module conventions, pkts
> notes and emulator docs that `AGENTS.md` refers to) hasn't been pushed to
> GitHub yet. For now it exists only locally, so other machines and other
> people can't install it.

Each project's `npm run emulator` (and so `npm run watchface` / `npm run app`
at the root) uses the wrapper: it sets `PEBBLE_QEMU_PATH=../tools/qemu`, then
builds and installs on emery with logs.
To use the wrapper with plain `pebble` commands, set the variable yourself from
the repo root:

```sh
export PEBBLE_QEMU_PATH="$PWD/tools/qemu"
```

One-time setup: in System Settings → Privacy & Security → **Accessibility**,
allow the app you run it from (Terminal, iTerm, VS Code, …). The resize, grab
release and quit confirmation use System Events. Without this permission the
window is still sharp, but at about 2.1× and with the grab.

Notes:

- The wrapper only applies when the emulator starts. If one is already running
  (for example a stock SDL one), run `pebble kill` first.
- The wrapper runs the SDK's `current` toolchain, so it keeps working after SDK updates.
- The menu bar shows QEMU's full Cocoa menus instead of SDL's small one. QEMU has
  no option to hide them.
- ⌘Q quits without asking, the same as with SDL.
- To go back to the stock emulator, run `pebble kill` and start it without
  `PEBBLE_QEMU_PATH` set (for example with `pebble install --emulator emery`).

## Documentation

Full SDK docs, tutorials, and API reference: <https://developer.repebble.com>
