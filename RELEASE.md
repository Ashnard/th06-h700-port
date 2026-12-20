# TH06 H700 port — release documentation, requirements and steps

This repository is the H700 port of **Touhou 6: the Embodiment of Scarlet Devil**
v1.02h (GPL-3.0). The `english` branch is the main H700 port branch (English 2.0
and later); `h700-port` at tag `v1.0` is the frozen Japanese 1.0 baseline.

- **Current release:** 2.0 English in the workspace release folder
  `releases/th06-2.0/` (release notes and package hashes:
  `releases/th06-2.0/README.md` and `SHA256SUMS.txt`).
- **Port branch/tag:** `english`; annotated tag `v2.0` at code commit
  `561946e4bce1da43d003d62936e8806488a1f1ab`.
- **Source archive:** `th06-2.0-source.tar.gz` from the `english` branch at
  commit `d9a5b30f0506a1236429f5254029a56c8da44464` (v2.0 plus
  documentation/licensing updates and upstream portable PR #542 fixes; game
  code matches the release binary). The current branch also has later
  documentation-only commits.
- **Release binary:** `th06.aarch64`, 2,107,936 bytes, ELF64 AArch64 PIE, max
  `GLIBC_2.34`, SHA-256 prefix `2940764d7af951ee` (full hash in
  `releases/th06-2.0/README.md` and `SHA256SUMS.txt`).
- Related docs: [BUILDING.md](BUILDING.md) (exact build/toolchain details),
  [ENGLISH.md](ENGLISH.md) (translation layer and generator), and
  [PROGRESS.md](PROGRESS.md) (validation history and current status).

## 1. Player requirements

- Anbernic H700 handheld (Allwinner H700, Mali-G31 MP2, 640×480; e.g. RG35XX H).
- **NextUI / BaseOS:** use the clean `th06-nextui.zip` package. It does **not**
  bundle `libSDL2-2.0.so.0`; NextUI supplies its own SDL2 2.28.5 (`mali` driver).
  The package bundles the compatible SDL2_image/SDL2_ttf/FreeType/libpng/zlib/
  Brotli stack.
- **muOS / Knulli:** use the clean `th06-muos.zip` package, which bundles the
  clean KMSDRM/Wayland SDL2 stack plus the same support libraries. The
  muOS/Knulli 2.0 package is **not device-validated** in this workspace.
- **Original Japanese v1.02h data (not distributed):** copy these six DAT files
  into the game folder:
  `紅魔郷CM.DAT`, `紅魔郷ED.DAT`, `紅魔郷IN.DAT`, `紅魔郷MD.DAT`,
  `紅魔郷ST.DAT`, `紅魔郷TL.DAT`.
  - Optional BGM: copy `bgm/th06_*.wav` into `th06/bgm/`. WAV loop tables are
    read from `紅魔郷MD.DAT`; external `.pos` files are optional overrides.
  - Do **not** copy the original `.exe`; it is not needed at runtime.
  - Clean packages contain **no DAT archives, BGM or MS Gothic**.
- **English translation:** the clean package ships a pre-generated `english/`
  override tree (THPatch `lang_en`, CC BY-SA 4.0). No thcrap runtime is needed.
  - English is active by default when `english/` is present (the log reports
    `English override : english/msg1.dat`).
  - Delete or rename `th06/english/` to play with the original Japanese
    resources and text; no rebuild is needed.
  - Bundled fonts: `Aroania.ttf` (English ASCII text, free-use notice in
    `licenses/Aroania-LICENSE.txt`) and `NotoSansJP-Regular.ttf` (Japanese
    fallback, SIL OFL 1.1). `msgothic.ttc` remains optional and is not
    distributed in clean packages.
  - Keep `licenses/TH06-English-NOTICE.txt`, `licenses/TH06-English-CC-BY-SA-4.0.txt`
    and `licenses/Aroania-LICENSE.txt` with any redistributed translation/font
    assets.
- **Internal test packages:** `th06-nextui-test.zip` and `th06-muos-test.zip`
  include copyrighted game DATs, BGM WAVs and MS Gothic for local device tests
  only. **Never publish, share or redistribute them.**

Known limitations: endings are not translated yet; the character-select
title/name layout and title-screen ring/subtitle are the original composition
and may be tight for English; control/menu text uses the bundled fonts.

## 2. Install and update steps

Clean package layout: package-root `README.md`, `Touhou 6.sh`, `port.json`,
`gameinfo.xml`, `screenshot.jpg`, and `th06/` containing `th06.aarch64`,
`th06.ini`, fonts, `english/`, `BUILDING.md`, `licenses/` and
`libs.aarch64/`. (TH06 keeps the package metadata at the package root; it is
not duplicated inside `th06/`.)

### NextUI / BaseOS

1. Place `Touhou 6.sh` at `Roms/Ports (PORTS)/.ports/Touhou 6.sh` and copy it
   to `Roms/Ports (PORTS)/Touhou 6.sh` for the NextUI Ports menu.
2. Copy the contents of `th06/` into `Roms/Ports (PORTS)/.ports/th06/`.
3. Copy the six Japanese DATs into `.ports/th06/`; optionally copy
   `bgm/th06_*.wav` into `.ports/th06/bgm/`. Do not copy the original `.exe`.
4. Launch **Touhou 6** from the Ports menu. Keep `english/` for English or
   delete/rename it for Japanese.

### muOS / Knulli

1. Copy `Touhou 6.sh` to `/roms/ports/`.
2. Copy the contents of `th06/` to `/roms/ports/th06/`.
3. Copy the six DATs (and optional `bgm/th06_*.wav`) into `/roms/ports/th06/`.
4. Launch **Touhou 6** from the Ports menu.

### Updating without losing user data

Copy the new clean package's `Touhou 6.sh` and `th06/` files over the existing
install **without deleting** the game folder. Preserve the user's original
DATs, optional `bgm/`, config (`*.cfg`), score/replay data, logs, custom fonts
and any other user files. Do not disturb the other ports or `.media/Touhou 6.png`.
Automated device transfers must only copy and verify hashes; do **not** launch
the transferred build for self-validation.

### Controls

| Input | Action |
|---|---|
| D-pad / left stick | Move |
| South face (`b`) / `Z` | Shoot / confirm |
| East face (`a`) / `X` | Bomb / cancel |
| L1 | Focus |
| R1 | Skip dialogue |
| Start | Pause / menu |
| Back | Home (result screen) |
| **Menu (Guide) + Start** | **Exit cleanly and save the config** |

## 3. Build requirements and steps

### Requirements

- **Ubuntu 22.04** cross-build environment (WSL distro `h700-build` in this
  workspace or Ubuntu 22.04 Docker). Do not use Ubuntu 24.04 for releases: it
  raises the glibc floor to `GLIBC_2.38`; release binaries must stay at
  `GLIBC_2.34`.
- Packages installed by `tools/build_th06_en_aarch64.sh` / `BUILDING.md`:
  `ca-certificates build-essential python3 pkg-config file`,
  `g++-aarch64-linux-gnu binutils-aarch64-linux-gnu`, arm64 multiarch
  `libsdl2-dev:arm64 libsdl2-image-dev:arm64 libsdl2-ttf-dev:arm64
  libfreetype-dev:arm64`.
- Release flags: `-O2 -std=gnu++20 -DNDEBUG`, `-static-libstdc++ -static-libgcc`;
  see [BUILDING.md](BUILDING.md) for the exact `Makefile.aarch64` invocation
  and SDL2 prefix handling.
- For native smoke tests: a host build of this branch, Xvfb, ImageMagick
  (`import`/`montage`), `xdotool`, Mesa software GLES, and the audio-isolation
  setup below (no host audio).

### Cross-build

From the workspace root in Ubuntu 22.04 (Docker usage in the wrapper header;
inside WSL `h700-build` run the same build from `h700-port/`):

```sh
docker run --rm --mount "type=bind,source=$PWD,target=/src" \
  -w /src/h700-port ubuntu:22.04 bash /src/tools/build_th06_en_aarch64.sh
# Output: h700-port/th06; packaged as th06/th06.aarch64.
```

Verify the binary:

```sh
file th06                                      # ELF64 AArch64 PIE
aarch64-linux-gnu-readelf -d th06 | grep -E 'NEEDED|RPATH|RUNPATH'
aarch64-linux-gnu-objdump -T th06 | grep -o 'GLIBC_[0-9.]*' | sort -Vu | tail -1
                                               # expected: GLIBC_2.34
sha256sum th06                                 # full hash in release README/SHA256SUMS
grep -a -o "English override" th06 | head -1  # English build marker
```

Release checks: 2,107,936 bytes, max `GLIBC_2.34`, no Fontconfig dependency,
libstdc++/libgcc static, and the same binary SHA-256 in all four release
packages.

### Generate the English override tree (offline)

Requires Python 3 and Pillow (for `*_a.png` alpha masks):

```sh
python3 tools/th06_english.py \
  --game-dir "/path/to/Touhou 6 - The Embodiment of Scarlet Devil" \
  --patch-dir "/path/to/thcrap/repos/thpatch/lang_en" \
  --out "/path/to/th06/english"
```

The generated tree has 54 files: patched `msg1.dat`..`msg7.dat` (CP932
override files), UI/texture overrides with generated `*_a.png` masks,
`spells.dat` (64 enemy spell names) and related data. Endings are not generated
yet. The tree is git-ignored and must not be committed or placed in the source
archive; clean packages ship a pre-generated copy with the CC BY-SA 4.0/Aroania
notices. See [ENGLISH.md](ENGLISH.md).

### Native smoke test (audio-isolated)

Build/run the native host binary with a writable run directory containing the
original DATs, optional `bgm/`, bundled fonts and (for English) the generated
`english/` tree. **Never produce host audio in tests.** Use audio isolation:

```sh
mkdir -p /tmp/noaudio
cat > /tmp/alsa-null.conf <<'EOF'
pcm.!default { type null }
ctl.!default { type null }
EOF
unshare -m bash -c '
  mount --bind /tmp/noaudio /mnt/wslg
  export PULSE_SERVER=unix:/tmp/noaudio/pulse
  export XDG_RUNTIME_DIR=/tmp/noaudio
  export ALSA_CONFIG_PATH=/tmp/alsa-null.conf
  export SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 DISPLAY=:97
  export LIBGL_ALWAYS_SOFTWARE=1
  Xvfb :97 -screen 0 640x480x24 -nolisten tcp >/tmp/xvfb.log 2>&1 &
  sleep 1
  ./th06 >stdout.txt 2>stderr.txt &
  sleep 20
  # capture/stop as needed; kill the game and Xvfb when done
'
```

Checks: English title/menus/dialogue/stage 1 render with no crash and
`log.txt` shows `English override : english/msg1.dat`; removing/renaming
`english/` restores Japanese text; exit/hotkey saves the config. Do not launch
the transferred device build in automated tests; user performs device testing.

## 4. Release assembly, verification and device transfer

Create `releases/th06-<version>/` containing:

- Clean publishable packages: `th06-nextui.zip`, `th06-muos.zip`.
  - NextUI: **no** `th06/libs.aarch64/libSDL2-2.0.so.0`; muOS: bundled SDL2
    stack. Both include the shared SDL2_image/SDL2_ttf/FreeType/libpng/zlib/
    Brotli libraries.
  - No game DATs, BGM or MS Gothic. Include `th06.aarch64`, `Touhou 6.sh`,
    `th06.ini`, `Aroania.ttf`, `NotoSansJP-Regular.ttf`, `BUILDING.md`,
    `ENGLISH.md`, `english/` (54 files + `README.txt`), `licenses/`
    (`GPL-3.0.txt`, `NotoSansJP-OFL.txt`, `Aroania-LICENSE.txt`,
    `TH06-English-NOTICE.txt`, `TH06-English-CC-BY-SA-4.0.txt`, `SOURCE.txt`,
    library notices), package-root metadata/README/screenshot, and the bundled
    libraries.
- Local-only internal test packages: `th06-nextui-test.zip`,
  `th06-muos-test.zip` — include game DATs, BGM WAVs and MS Gothic for local
  tests only with `DO NOT REDISTRIBUTE` warnings. Keep them **outside**
  `releases/` (outside the release/upload tree); never publish or put them in a
  release folder.
- `th06-<version>-source.tar.gz`: `git archive` of the release/documentation
  commit, no game data, original `.exe`, generated `english/` tree or build
  products.
- `README.md` (release notes, package table, changes, verification, install,
  known issues, credits), `VERSION`, `screenshot.jpg` (640×480) and
  `SHA256SUMS.txt` covering every other file.

Verification checklist:
- [ ] All four packages carry the same `th06/th06.aarch64` matching the
      expected size/SHA-256; ELF64 AArch64 PIE; max `GLIBC_2.34`; static
      libstdc++/libgcc; no Fontconfig.
- [ ] Clean packages contain no game DATs/BGM/MS Gothic; test packages contain
      the expected data/BGM hashes; NextUI has no bundled SDL2; muOS includes it.
- [ ] `english/` has the exact 54-file tree + `README.txt` in every package and
      no generated tree is in the source archive.
- [ ] Licences/attribution notices, `SOURCE.txt` branch/tag/source archive
      commit, metadata (`port.json`, `gameinfo.xml`), README warnings and
      `SHA256SUMS.txt` are valid; `VERSION` and 640×480 `screenshot.jpg` are
      present.
- [ ] Release folder contains no `*-test.zip` local-only packages and no
      original game data/exe/BGM/MS Gothic; test packages live outside `releases/`.
- [ ] All earlier release folders (`th06-1.0/` etc.) remain unchanged and match
      their own `SHA256SUMS.txt`.
- [ ] Repository working tree is clean at the expected commit; tag `v2.0` and
      refreshed `git-bundles/th06-h700-port.bundle`/`th06-english.bundle`
      contain the release; no generated `english/` is committed.

Device transfer (NextUI/BaseOS on RG35XX H via ADB, no launching):
1. Confirm the device is connected (`adb devices`) and no game process is
   running.
2. Snapshot hashes of `.ports/th06/`, the other ports and `.media/Touhou 6.png`.
3. Push `Touhou 6.sh` to `.ports/Touhou 6.sh` and the NextUI ports folder copy,
   and push the clean `th06/` files over `.ports/th06/` without deleting
   user files. `chmod 755` the binary, libraries and launcher.
4. Verify every clean package file matches the new package hash, all
   pre-existing user files remain unchanged, other ports/media are untouched,
   and no process was started. Never launch the build in automated steps.
5. After the user reports device test results, record the validation status in
   this repo's [PROGRESS.md](PROGRESS.md) and the release documentation. If
   issues are found, create a new version folder/tag; do not alter prior
   release folders. For docs-only updates, sync only changed docs and preserve
   user data.
