# Taisei Project for the Wii U

[![Wii U build](https://github.com/vbarros22/taisei-wiiu/actions/workflows/wiiu.yml/badge.svg?branch=wiiu)](https://github.com/vbarros22/taisei-wiiu/actions/workflows/wiiu.yml)

**[Taisei Project](https://taisei-project.org), the free and open source Touhou fan game, on the Wii U**, running natively under
[Aroma](https://aroma.foryour.cafe/).

This is a port of Taisei Project v1.4.2. It uses the game's OpenGL 3.3 renderer unchanged, drawing through
[gx2gl](https://github.com/vbarros22/gx2gl), an OpenGL 3.3 implementation on top of the Wii U's GX2. The game data is free too:
the download has everything, there is nothing else to buy or copy.

> **Version 0.2.0** · tested on one real Wii U (Aroma) · everything included
>
> Made with supervised AI; every ✅ below was checked by a person on a physical console. [How it was made ↓](#how-this-port-was-made)

**[⬇ Download the latest release](https://github.com/vbarros22/taisei-wiiu/releases)**

| | |
|---|---|
| ![Title screen](wiiu/screenshots/title.jpg) | ![Character select](wiiu/screenshots/character-select.jpg) |
| ![Lasers and bullets](wiiu/screenshots/stage-lasers.jpg) | ![The staircase](wiiu/screenshots/stage-stairs.jpg) |

<sub>Captured on a Wii U at 1080p; the frame rate counter is in the bottom right corner.</sub>

---

## What works

| | Meaning |
|---|---|
| ✅ | Works, verified on a real console |
| ⚠️ | Works, with a caveat |
| 🚧 | Not implemented yet (could be) |
| ❔ | Not tested yet |

### Game

| | Status | Notes |
|---|:---:|---|
| Story mode, stages 1 to 6 | ✅ | |
| Extra stage | ❔ | should work like the others |
| Stage practice | ✅ | |
| Spell practice | ❔ | |
| Saving replays, watching them | ✅ | |
| Progress and settings | ✅ | kept in `sd:/wiiu/apps/taisei/storage/` |
| Attract-mode demos on the title screen | 🚧 | turned off: they loaded stages while the menu sat idle |
| Changing the player name | 🚧 | needs an on-screen keyboard |

### Graphics and sound

| | Status | Notes |
|---|:---:|---|
| OpenGL 3.3 renderer (`gl33`) | ✅ | through gx2gl, with all the stage effects |
| TV and GamePad | ✅ | the TV picture is mirrored to the GamePad |
| Resolution | ⚠️ | menus and HUD at the TV's resolution; stages render at 720p and are scaled up, because the GPU can't fill them at 1080p and 60 fps |
| Compressed (BC) textures | ✅ | loaded as the GPU's own format: less memory and faster loading |
| Shader cache on the SD card | ✅ | the first run compiles shaders, later runs load them (`sd:/wiiu/gx2gl/shadercache/`) |
| Texture size | ⚠️ | at most 2048 px, 3D materials 1024 or 512 px, to fit in the Wii U's memory |
| Music and sound effects | ✅ | |
| Speed | ⚠️ | playable, but not full speed: the picture updates 20 to 30 times a second, and very busy patterns slow the game itself down |

### Controls and system

| | Status | Notes |
|---|:---:|---|
| GamePad buttons and sticks | ✅ | change them in Options → Gamepad |
| Pro Controller | ✅ | |
| Wii Remote, Classic Controller | ❔ | |
| GamePad touch screen, rumble | 🚧 | |
| HOME Menu | ✅ | |
| Quitting from the game's menu | ✅ | back to the Wii U Menu |
| Crash and performance log | ✅ | `sd:/wiiu/apps/taisei/taisei.log` |

---

## Installing

Unzip `taisei-wiiu-sd.zip` at the root of the SD card. You get:

```
sd:/wiiu/apps/taisei.wuhb
sd:/wiiu/apps/taisei/data/00-taisei.zip         the game data
sd:/wiiu/apps/taisei/data/gamecontrollerdb.txt
```

Saves, replays and settings go to `sd:/wiiu/apps/taisei/storage/`, and the log of the last run to `sd:/wiiu/apps/taisei/taisei.log`.

## Known issues

- The first run of each stage takes longer while its shaders compile; later runs load them from the SD card.
- Quitting doesn't free the game's resources one by one (the system does it when the app closes): doing it by hand hung the console.

## Reporting problems

Every run writes `sd:/wiiu/apps/taisei/taisei.log`, with the faulting address and a backtrace if the game crashes. Please
[open an issue](https://github.com/vbarros22/taisei-wiiu/issues) with the log and a photo of the screen if something looks wrong.

For testing, `sd:/wiiu/apps/taisei/env.txt` takes `NAME=value` lines:

| Line | Effect |
|---|---|
| `TAISEI_WIIU_PERF_LOG=1` | a performance report in the log every few seconds |
| `WIIU_NO_GAMEPAD_MIRROR=1` | TV only, no copy to the GamePad |
| `WIIU_NO_SHADER_CACHE=1` | compile every shader, keep none on the SD card |
| `TAISEI_BASISU_FORCE_UNCOMPRESSED=1` | textures decoded to RGBA on the CPU instead of BC |

---

## Building

GitHub Actions builds every push (`.github/workflows/wiiu.yml`); the SD card files are in the run's artifacts, and creating a
`wiiu-*` tag publishes a release. It uses devkitPPC, wut, `wiiu-sdl2` and the [gx2gl SDK](https://github.com/vbarros22/gx2gl/releases),
like the Switch port: `wiiu/crossfile.sh` prints the Meson cross file. The Wii U code is in `src/arch_wiiu.c`, and the other changes
are marked with `__WIIU__`.

## How this port was made

The code was written with an AI assistant (Claude), supervised and directed by a person who built every change, ran it on a Wii U and
reported back with logs and photos. Nothing is marked ✅ without that. Most problems were found the same way: the port writes detailed
logs, and fixes went in only after a log showed the cause. One example: a crash when quitting turned out to be the audio thread
overflowing its 32 KB stack while decoding music, and was found by checking the heap after every log line.

## Credits and license

- [Taisei Project](https://github.com/taisei-project/taisei) by the Taisei Project team, a fan game of
  [Touhou Project](https://en.touhouwiki.net/wiki/Touhou_Project) by ZUN (Team Shanghai Alice). The original upstream README is in
  [README.taisei.rst](README.taisei.rst).
- [devkitPro / wut](https://github.com/devkitPro/wut), [SDL2 for the Wii U](https://github.com/devkitPro/SDL),
  [gx2gl](https://github.com/vbarros22/gx2gl) and [CafeGLSL](https://github.com/vbarros22/CafeGLSL).
- Wii U port by vbarros22.

The code is under the MIT license and the game's assets under their own licenses: see [COPYING](COPYING).
