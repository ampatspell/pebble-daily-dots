# hello

A Pebble watchapp/watchface written in C using the Pebble SDK.

## Building & running

```sh
pebble build                          # build for all targetPlatforms
pebble install --emulator emery       # install on the emery emulator
pebble install --phone <ip>           # install to a paired phone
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

`npm run emulator` uses the wrapper: it sets `PEBBLE_QEMU_PATH=./tools/qemu`,
then builds and installs on emery with logs. To use the wrapper with plain
`pebble` commands, set the variable yourself from the repo root:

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

## Target platforms

`targetPlatforms` in `package.json` controls which watches you build for. The
modern Pebble hardware is **emery** (Pebble Time 2), **gabbro** (Pebble Round
2), and **flint** (Pebble 2 Duo); the original Pebble platforms (aplite,
basalt, chalk, diorite) are included by default for backwards compatibility.

With `"flexible": true` beside it, `rect` and `round` build one binary for every
display of that shape, in colour and in black and white, so the app also fills
the display of watches newer than the SDK. Lay out from the window bounds rather
than from a display size, and ask `platform_has_feature()` for what a watch has.
Run `pebble doctor` to find what ties the source to one display.

## Project layout

```
src/c/           C source for the watchapp
src/pkjs/        PebbleKit JS (phone-side) source, if any
worker_src/c/    Background worker source, if any
resources/       Images, fonts, and other bundled resources
package.json     Project metadata (UUID, platforms, resources, message keys)
wscript          Build rules — usually no need to edit
```

By default this project is configured as a watchapp. To make it a watchface,
set `pebble.watchapp.watchface` to `true` in `package.json`.

## Documentation

Full SDK docs, tutorials, and API reference: <https://developer.repebble.com>
