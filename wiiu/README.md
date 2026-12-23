# Taisei Project for Wii U (experimental)

[Taisei Project](https://taisei-project.org) v1.4.2, a free, open source
Touhou Project fan game, ported to the Wii U. Its OpenGL 3.3 renderer runs
on [gx2gl](https://github.com/vbarros22/gx2gl) (a fork of [ExpansionPak/gx2gl](https://github.com/ExpansionPak/gx2gl)), an OpenGL implementation
on top of GX2. Needs Aroma. The game data is free too: nothing else to buy
or copy.

## Installing

Unzip `taisei-wiiu-sd.zip` at the root of the SD card. You get:

    sd:/wiiu/apps/taisei.wuhb
    sd:/wiiu/apps/taisei/data/00-taisei.zip      (the game data)
    sd:/wiiu/apps/taisei/data/gamecontrollerdb.txt

Saves, replays and settings go to `sd:/wiiu/apps/taisei/storage`.

## Playing

The picture goes to the TV and is mirrored to the GamePad. The GamePad and
Pro Controllers work; the buttons can be changed in Options → Gamepad.

Stages render at 720p (the menus and the HUD at the TV's resolution): the
Wii U's GPU can't fill the stages at 1080p and 60 fps.

## Known issues

- Loading a stage takes a while, and textures are loaded at most 2048 px
  (3D materials at 1024 px) to fit the Wii U's memory.
- Quitting skips freeing the game's resources, which hangs otherwise.
- No attract-mode demos in the title screen.

## Problems

Every run writes `sd:/wiiu/apps/taisei/taisei.log`, with a backtrace if
the game crashes. Attach it to bug reports.

For testing, `sd:/wiiu/apps/taisei/env.txt` takes `NAME=value` lines, for
example `TAISEI_WIIU_PERF_LOG=1` (a performance report in the log every
few seconds), `WIIU_NO_GAMEPAD_MIRROR=1` (TV only),
`WIIU_NO_SHADER_CACHE=1` (compile every shader, keep none on the SD) or
`TAISEI_BASISU_FORCE_UNCOMPRESSED=1` (textures decoded to RGBA on the CPU).

## Building

`.github/workflows/wiiu.yml` builds it with devkitPPC and wut, like the
Switch port: `wiiu/crossfile.sh` prints the Meson cross file. Creating a
`wiiu-*` tag publishes a release with the SD card files.
