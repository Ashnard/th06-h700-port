# Building the H700 aarch64 port

This describes the exact build used for `th06.aarch64`. The `english` branch is the main H700
port branch going forward (English 2.0 and later); `h700-port` at tag `v1.0` is the frozen
Japanese 1.0 baseline. The upstream portable branch is the base.

The current `english` branch also includes upstream portable fixes from PR #542 (replay date
month display and result-screen completion progress by difficulty). Release 2.1 adds the
TH07/TH08-style bold 26 px English text renderer (bundled Noto Sans JP, or optional MS Gothic),
fixes the hiscore/name-entry and replay name overflow crashes, and removes the obsolete Aroania
font from the packages. The 2.1 refresh also fixes translated boss-intro captions (`<tag$TEXT$REF>`
tags display TEXT; the line-1 boss name is centred under the right-aligned line-0 title).

## What changed from upstream

* Runtime output geometry: the backend queries the real drawable, letterboxes the 640×480 game to 4:3,
  and uses scissor + a full black clear so pillarbox/letterbox bars stay black. `GAME_WINDOW_*_REAL`,
  `VIEWPORT_*` and the resolution-scale macros are gone.
* Window creation uses `SDL_WINDOW_FULLSCREEN_DESKTOP` instead of a 640×480 mode switch.
* WAV BGM: `LoadPos` reads the `th06_XX.pos` loop tables from `紅魔郷MD.DAT` first (the original
  location), with an external `bgm/th06_XX.pos` fallback second. The mixer writes at the correct
  interleaved offset; only if no loop table can be found does the whole file loop.
* Audio: the device uses a 1024-sample buffer; the producer thread prefills and keeps a 2048-frame queue (~70 ms total latency) and
  never drops samples when the device runs behind. BGM is read as true stereo and mixed at 2x gain and the final mix is
  clamped, so the music is audible without wrapping the i16 samples.
* Audio teardown no longer joins a thread that was never started when audio init fails.
* `GameErrorContext::Flush` guards `fopen`/message box; SIGTERM/SIGINT perform a clean shutdown so the
  config is written.
* NPOT textures use `GL_CLAMP_TO_EDGE` on GL/GLES2.
* Backends value-initialise their objects so failed window/renderer creation cannot delete garbage.
* SDL 2.0.20 compatibility for `SDL_FLOATWORDORDER` (added in 2.0.22).

## Target devices and toolchain

The H700 family is Allwinner H700 (4× Cortex-A53 up to 1.5 GHz, Mali-G31 MP2,
1 GB LPDDR4). Panel classes are 640×480 (RG28XX, RG35XX H/Plus/SP, RG40XX H/V),
720×480 (RG34XX, RG34XX SP) and 720×720 (RG CubeXX). Build release binaries with
Ubuntu 20.04/22.04: this keeps the required symbol floor at `GLIBC_2.34` (Ubuntu 24.04
raises it to `GLIBC_2.38`). Release builds compile out `utils::DebugPrint` and backend
diagnostics; build a Debug binary (`-DDEBUG`) when bringing up a renderer or device.

## Music loop notes

TH06 stores its WAV loop points inside `紅魔郷MD.DAT`, not in `bgm/`: the archive holds
17 `th06_XX.pos` entries (8 bytes each: `<loopStart sample>.4b <loopEnd sample>.4b`),
the 17 MIDI files, `musiccmt.txt` and `ver0102.dat`. Port commit `95b094f` makes
`SoundPlayer::LoadPos` try the PBG3 archive entry first (`FileSystem::OpenPath(path, 0)`),
fall back to an extracted external `bgm/th06_XX.pos` (`OpenPath(path, 1)`), and only
fall back to whole-file looping if neither exists. Previously only external files were
tried, so the archive `.pos` entries were ignored and tracks looped the whole WAV from
sample 0.

Verified under the software renderer with the real data:

```text
BGM loop bgm/th06_01.pos: 264615..2611365 of 2801664
```

This is the authored intro/loop range, not the whole track. The fix is included in all
TH06 1.0, 2.0 and 2.1 packages/source archives (contained in tags `v1.0`, `v2.0` and `v2.1`). On H700
there is no General MIDI synth, so MIDI output is silent; select WAV BGM in the in-game
Options menu. TH07 is not affected: its loop metadata is `bgm/thbgm.fmt` inside
`th07.dat` (`introLength`/`totalLength` per track), not `.pos` files.

From the workspace root, `tools/build_th06_en_aarch64.sh` wraps this build inside an
Ubuntu 22.04 Docker container.

## Prerequisites

An aarch64 Ubuntu 20.04/22.04 environment (native, chroot, or `docker run --platform linux/arm64`)
with:

```sh
apt-get install -y build-essential python3 pkg-config \
  libasound2-dev libpulse-dev libudev-dev libdrm-dev libgbm-dev \
  libegl1-mesa-dev libgles2-mesa-dev libwayland-dev libxkbcommon-dev \
  libdecor-0-dev libfreetype-dev libpng-dev libjpeg-dev zlib1g-dev \
  libbrotli-dev libbz2-dev
```

## NextUI / BaseOS note

NextUI (BaseOS) does **not** use PortMaster's SDL2 stack. It ships its own patched **SDL2 2.28.5**
with a custom `mali` video driver, and its launcher puts the port's own libs first. The bundled
SDL2 in this package is built for KMSDRM/Wayland (PortMaster on muOS/Knulli) and cannot create a
window under NextUI.

For NextUI, remove the bundled SDL2 from the port:

```sh
rm th06/libs.aarch64/libSDL2-2.0.so.0
```

Leave `libSDL2_image`, `libSDL2_ttf`, FreeType etc. in place; they are ABI-compatible with NextUI's
SDL2 2.28.5. The diagnostic build prints the runtime SDL version and video driver to `launch.log`, so
you can confirm `runtime 2.28.5` and `SDL video driver: mali`.

## 1. Build the SDL stack

The package uses a clean SDL2 stack with no X11 dependency:

```sh
JOBS=4 sh tools/build_sdl_stack.sh
```

This downloads/builds:

* SDL2 2.30.9 — KMSDRM + Wayland, OpenGL/GLES, ALSA + PulseAudio, no X11
* SDL2_image 2.8.2 — PNG/JPG only (stb)
* SDL2_ttf 2.22.0 — no HarfBuzz, system FreeType

It installs to `/opt/sdl2`. The resulting libraries have no hard X11/HarfBuzz/TIFF/WebP dependencies.

## 2. Font

```sh
python3 tools/fetch_font.py
```

Downloads Noto Sans JP Regular (SIL OFL 1.1) as `NotoSansJP-Regular.ttf` and the OFL licence.
The file is an OTF container under the `.ttf` name the engine expects; FreeType detects it by header.
`msgothic.ttc` remains optional and takes priority when present. From 2.1 onward, English text
uses this same 26 px bold MS Gothic/Noto renderer as TH07/TH08; `Aroania.ttf` is no longer needed
or shipped.

## 3. Build the game

```sh
make -f Makefile.aarch64 clean
make -f Makefile.aarch64 SDL2_PREFIX=/opt/sdl2 -j"$(nproc)"
strip th06
```

The binary is an ELF64 AArch64 PIE, roughly 2 MB.

## 4. Assemble the package

```sh
PORT_COMMIT=$(git rev-parse --short HEAD) sh tools/package_port.sh
```

If packaging from inside the Docker mount, pass the hash explicitly (the worktree `.git` file points at
a Windows path that the container cannot read):

```sh
docker exec -e PORT_COMMIT="$(git rev-parse --short HEAD)" th06-build sh /work/h700-port/tools/package_port.sh
```

This copies `th06.aarch64`, the font, the SDL stack libraries and the licence texts into
`/work/dist/th06/`. The required runtime libraries are:

```
libSDL2-2.0.so.0
libSDL2_image-2.0.so.0
libSDL2_ttf-2.0.so.0
libfreetype.so.6
libpng16.so.16
libz.so.1
libbrotlidec.so.1
libbrotlicommon.so.1
```

## 4b. Source tarball (GPL)

The package ships a GPLv3 binary. Keep the corresponding source available, for example:

```sh
git archive --format=tar.gz -o /work/dist/th06-source.tar.gz HEAD
```

The tarball does not include the Noto font (it is fetched by `fetch_font.py`) or any game data.

## 5. Unit checks

```sh
g++ -std=gnu++20 -Isrc tools/test_viewport.cpp -o /tmp/test_viewport && /tmp/test_viewport
sh tools/test_font.sh
```

The viewport test covers 640×480, 720×480, 720×720, 1280×720, 1024×600 and portrait sizes. The
font test renders Japanese text through SDL2_ttf.

## 6. Smoke test

Without game data, the game should reach config/video/audio/font init and then fail gracefully on the
missing DAT files:

```sh
cd /work/h700-port
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./th06; echo $?
cat log.txt
```

Expected: a 56-byte `東方紅魔郷.cfg`, a `log.txt` ending with missing `data/wav/...` / `data/text.anm`
errors, and no crash.

## 6b. Exit hotkey / clean shutdown

Menu+Start is the PortMaster-style exit combo. It is handled by the game, not by gptokeyb2's
force-kill path:

* `th06.ini` maps `guide` to F12, `start` to Esc and `back` to Home.
* The main loop exits when F12+Esc (Menu+Start) or Home+Esc (Back/Select+Start) is held.
* The launch script starts gptokeyb2 with `HOTKEY=l3`, moving gptokeyb2's own hotkey away from Back
  so it cannot `pkill -9` the game mid-write.
* Breaking the loop saves `東方紅魔郷.cfg` and returns through `pm_finish`.

## 7. Hardware test

Copy the package to `/roms/ports/th06/`, add the six DATs and (optionally) `bgm/*.wav`/`*.pos`, then
test on RG35XX H (640×480), RG34XX (720×480) and RG CubeXX (720×720) under muOS and Knulli. Check
letterboxing, text, 60 fps in stage 6, audio, D-pad/face buttons, Start pause, hotkey exit and save
persistence.
