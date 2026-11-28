# hello

Monorepo for a set of Pebble projects written in C with the Pebble SDK.

## Layout

```
watchface/       "Day dots" watchface (C + TypeScript PebbleKit JS via pkts)
app/             "Day app" companion watchapp (same setup)
tools/qemu       Emulator wrapper for a sharp 2x window on macOS (see below)
AGENTS.md        Instructions for coding agents, shared by every project
CLAUDE.md        Claude Code entry point (includes AGENTS.md)
.clang-format    C formatting, shared (clang-format finds it from any subfolder)
.vscode/         Editor settings for the whole repo
```

Each project is a standalone Pebble project with its own `package.json`,
`wscript`, `node_modules/` and `build/`. Run `pebble` and `npm` commands from
inside the project folder:

```sh
cd watchface
npm install
npm run emulator        # DEV build, install on emery with the wrapper below, stream logs
```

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

Each project's `npm run emulator` uses the wrapper: it sets
`PEBBLE_QEMU_PATH=../tools/qemu`, then builds and installs on emery with logs.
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
