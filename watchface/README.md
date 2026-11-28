# Day dots (watchface)

A Pebble watchface written in C, with a TypeScript PebbleKit JS side built by
[pkts](https://github.com/jccit/PebbleKit.ts).

- A pixel clock sits over a grid of dots that fills the screen.
- The phone sends a start time. The dots turn dark in proportion to the time
  elapsed since then, and all of them are dark after 16 hours.
- The watch saves the start time, so it shows immediately on relaunch. It also
  asks the phone for the start time when it launches; the phone sends it on
  `ready` and whenever the watch asks.

Run the commands below from this folder; the repo is an npm workspaces monorepo, so
install dependencies once at the root (`npm install` there). The shared setup (agent instructions,
formatting, the emulator wrapper) is described in the [repo README](../README.md).

## Building & running

```sh
npm run emulator                      # DEV build + install on emery with the sharp-window wrapper, streams logs
DEV=1 pebble build                    # development build for all targetPlatforms
pebble build                          # release build (no DEV define)
pebble install --emulator emery       # install on the emery emulator
pebble install --phone <ip>           # install to a paired phone
npm run format                        # clang-format the C sources
```

`pebble build` first runs `npm run build` (pkts), which compiles `src/ts/` into
`src/ts-build/`. That folder is what gets bundled as PebbleKit JS.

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
src/c/           C source for the watchface
src/ts/          PebbleKit JS (phone-side) source in TypeScript
src/ts-build/    pkts output (generated, ignored)
package.json     Project metadata (UUID, platforms, resources, message keys) and npm scripts
tsconfig.json    TypeScript config (extends pkts)
wscript          Build rules: DEV define, runs pkts, bundles src/ts-build
```

This project is a watchface (`pebble.watchapp.watchface` is `true` in
`package.json`).
