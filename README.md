# Touhou 6: the Embodiment of Scarlet Devil — H700 port

H700 handheld port (`english` branch, release 2.0) for Anbernic H700 devices
(RG35XX H and related 640×480 H700 models), based on the GensokyoClub portable
branch. It is a native aarch64 SDL2/OpenGL ES port with an optional native
Touhou Patch Center English translation layer (no thcrap runtime).

## What you need to bring

- Your own Japanese **Touhou 6 v1.02h** game data. Copy these six files into the
  `th06/` game folder:
  `紅魔郷CM.DAT`, `紅魔郷ED.DAT`, `紅魔郷IN.DAT`, `紅魔郷MD.DAT`,
  `紅魔郷ST.DAT`, `紅魔郷TL.DAT`.
- Optional music: copy `bgm/th06_*.wav` into `th06/bgm/`. Loop points are read
  from `紅魔郷MD.DAT`; external `.pos` files are optional overrides.
- Do **not** copy the original Touhou 6 `.exe`; it is not needed.
- Use the clean package for your platform: `th06-nextui.zip` (NextUI / BaseOS)
  or `th06-muos.zip` (muOS / Knulli). Clean packages do **not** include game
  data, music or MS Gothic. Internal `*-test.zip` packages are local-only test
  builds and are not distributed.

English is enabled by the bundled `english/` folder in the clean package. Delete
or rename `th06/english/` to play with the original Japanese text/resources; no
rebuild is needed and no thcrap runtime is required. Bundled fonts are Aroania
(English) and Noto Sans JP (Japanese fallback). Keep the licence notices in
`th06/licenses/` when redistributing.

## Setup on NextUI / BaseOS

1. Download the clean **`th06-nextui.zip`** package.
2. Extract `Touhou 6.sh` into `Roms/Ports (PORTS)/.ports/` and copy it to
   `Roms/Ports (PORTS)/Touhou 6.sh` so it appears in the Ports menu.
3. Copy the contents of `th06/` into `Roms/Ports (PORTS)/.ports/th06/`.
4. Copy the six Japanese DATs (and optional `bgm/th06_*.wav` under
   `.ports/th06/bgm/`) into `Roms/Ports (PORTS)/.ports/th06/`.
5. Launch **Touhou 6** from the Ports menu. Keep `english/` for English or
   delete/rename it for Japanese.

## Setup on muOS / Knulli

1. Download the clean **`th06-muos.zip`** package (bundles the KMSDRM/Wayland
   SDL2 stack).
2. Copy `Touhou 6.sh` to `/roms/ports/`.
3. Copy the contents of `th06/` into `/roms/ports/th06/`.
4. Copy the six Japanese DATs (and optional `bgm/` files) into
   `/roms/ports/th06/`.
5. Launch **Touhou 6** from the Ports menu. The muOS/Knulli package is not
   device-validated; delete/rename `th06/english/` for Japanese.

More documentation: [RELEASE.md](RELEASE.md) (release notes/changelog),
[PROGRESS.md](PROGRESS.md) (validation history), [BUILDING.md](BUILDING.md)
(build steps), [ENGLISH.md](ENGLISH.md) (translation layer/generator).

The upstream portable README follows below.

---

[![Discord][discord-badge]][discord] <- click here to join discord server.

[discord]: https://discord.gg/VyGwAjrh9a
[discord-badge]: https://img.shields.io/discord/1147558514840064030?color=%237289DA&logo=discord&logoColor=%23FFFFFF

This is the readme for the portable fork of EoSD. For the readme of the decomp project, see [here](https://github.com/GensokyoClub/th06/blob/master/README.md).

EoSD-portable is a port of Touhou 6 using SDL2 and OpenGL (with a more general renderer abstraction layer hopefully on the way).
This enables theoretical portability to any system supported by SDL2, with Linux, Windows, and macOS in particular being known to work.
Builds for the BSDs and other Unices are also almost certainly possible, but may require some slight modifications to the build system.

### Platform Requirements

- SDL2, SDL2-image, and SDL2-ttf support
- C++20 standard library support
- A little endian architecture (though big endian support is currently being worked on)
- OpenGL ES 1.1, OpenGL 1.3, or GL 2.1 / GL ES 2.0 / WebGL support

### Dependencies

EoSD-portable has the following dependencies:

- `SDL2`
- `SDL2_image`
- `SDL2_ttf`
- `libasound` (Optional and Linux-only, enables MIDI support. This will almost always be present as part of a desktop distro.)

On Windows and macOS, MIDI support uses the system APIs and needs no extra dependencies.

In addition, building uses [`premake5`](https://premake.github.io/download) and a compiler that supports C++20.

#### Building

In the repository root directory, run `premake5` with the desired build system as an argument (a list can be seen by running `premake5 --help`).
This will output the build files to the `build` directory, and then compilation may be done with the desired build system.

##### Build Options (Use with Premake Invocation)
`--no-asoundlib`: On Linux, doesn't build MIDI support. Removes libasound as a dev and runtime dependency
`--use-c23-embed`: Uses `#embed` for resource inclusion instead of a lua script in the Premake file.

##### Build Example (Debian-based Linux)

Obtain dependencies:

`sudo apt install build-essential libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libasound2-dev`

Generate makefile:

`premake5 gmake`

Compile:

`cd build && make -j16`

##### Build Example (macOS)

Install the Xcode Command Line Tools (provides the compiler), if not already present:

`xcode-select --install`

Obtain dependencies (using [Homebrew](https://brew.sh)):

`brew install premake sdl2 sdl2_image sdl2_ttf`

Generate makefile:

`premake5 gmake`

Compile:

`cd build && make -j16`

### Use

EoSD-portable is designed to be a drop-in replacement for the vanilla EoSD binary.
You will also need to add a font to your game directory with the filename `msgothic.ttc`.
This may be the actual MS Gothic, taken from a Windows machine, or a compatible font such as Kochi Gothic.
EoSD-portable uses the Japanese filenames (e.g. 紅魔郷CM.DAT, 東方紅魔郷.cfg). The `english`
branch is the main H700 port branch going forward: it adds native THPatch English overrides
through an optional `english/` directory; see [ENGLISH.md](ENGLISH.md). The `h700-port` branch
at tag `v1.0` is the frozen Japanese-only 1.0 baseline. Static patches and thcrap's runtime
loader are still not used.
A Japanese locale is not required.

# Decomp Credits

We would like to extend our thanks to the following individuals for their
invaluable contributions:

- @EstexNT for porting the [`var_order` pragma](scripts/pragma_var_order.cpp) to
  MSVC7.
