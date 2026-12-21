# Touhou 6: the Embodiment of Scarlet Devil — H700 port

H700 handheld port (`english` branch, release 2.1) for Anbernic H700 devices
(RG35XX H and related 640×480 H700 models). It is a native aarch64 SDL2/OpenGL
ES port with an optional native Touhou Patch Center English translation layer
(no thcrap runtime). Release 2.1 fixes the hiscore/name-entry and replay name
overflow crashes, switches English text to the TH07/TH08-style bold 26 px
Noto/MS Gothic renderer, and fixes the translated boss-intro captions so the
character name is shown centred under the boss title.

![Touhou 6: the Embodiment of Scarlet Devil running on H700 in English](screenshots/h700-english.jpg)

## What you need to bring

- Your own Japanese **Touhou 6 v1.02h** game data. Copy these six files into the
  `th06/` game folder:
  `紅魔郷CM.DAT`, `紅魔郷ED.DAT`, `紅魔郷IN.DAT`, `紅魔郷MD.DAT`,
  `紅魔郷ST.DAT`, `紅魔郷TL.DAT`.
- Optional music: copy `bgm/th06_*.wav` into `th06/bgm/`. Loop points are read
  from `紅魔郷MD.DAT`; external `.pos` files are optional overrides.
- Do **not** copy the original Touhou 6 `.exe`; it is not needed.
- Use the clean package for your platform: **`th06-nextui.zip`** for
  NextUI/BaseOS or **`th06-muos.zip`** for muOS/Knulli. Clean packages do not
  include game data, music or MS Gothic.

## Setup on NextUI / BaseOS

1. Download the clean **`th06-nextui.zip`** package.
2. Extract `Touhou 6.sh` into `Roms/Ports (PORTS)/.ports/` and copy it to
   `Roms/Ports (PORTS)/Touhou 6.sh` so it appears in the Ports menu.
3. Copy the contents of `th06/` into `Roms/Ports (PORTS)/.ports/th06/`.
4. Copy the six Japanese DATs (and optional `bgm/th06_*.wav` under
   `.ports/th06/bgm/`) into `Roms/Ports (PORTS)/.ports/th06/`.
5. Launch **Touhou 6** from the Ports menu.

## Setup on muOS / Knulli

1. Download the clean **`th06-muos.zip`** package (bundles the KMSDRM/Wayland
   SDL2 stack).
2. Copy `Touhou 6.sh` to `/roms/ports/`.
3. Copy the contents of `th06/` into `/roms/ports/th06/`.
4. Copy the six Japanese DATs (and optional `bgm/` files) into
   `/roms/ports/th06/`.
5. Launch **Touhou 6** from the Ports menu. The muOS/Knulli package is not
   device-validated.

## English language and fonts

English is enabled by the bundled `english/` folder in the clean package. Delete
or rename `th06/english/` to play with the original Japanese text/resources; no
rebuild is needed and no thcrap runtime is required. English text uses the same
TH07/TH08-style renderer as the other H700 ports: bold 26 px glyphs from the
bundled Noto Sans JP (`NotoSansJP-Regular.ttf`), or MS Gothic when you supply
`msgothic.ttc`, with outline, auto-fit and 0.72x dialogue compression. Keep the
licence notices in `th06/licenses/` when redistributing.

## Controls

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

## Documentation

- [RELEASE.md](RELEASE.md) — release notes and changelog
- [PROGRESS.md](PROGRESS.md) — validation history and known limitations
- [BUILDING.md](BUILDING.md) — build and toolchain steps
- [ENGLISH.md](ENGLISH.md) — English translation layer, text renderer and generator

## Credits and license

- Original game: Team Shanghai Alice / ZUN. Game data and music are not
  distributed.
- Upstream port: [GensokyoClub/th06](https://github.com/GensokyoClub/th06)
  `portable` branch. See the upstream README for upstream build documentation,
  history and credits.
- License: **GNU GPL v3 (GPL-3.0)**, the same license as upstream. H700 port
  changes remain under GPL-3.0; see [LICENSE](LICENSE).
- English translation and translated images: Touhou Patch Center `thpatch/lang_en`
  contributors, CC BY-SA 4.0; see [ENGLISH.md](ENGLISH.md),
  `TH06-English-NOTICE.txt` and `TH06-English-CC-BY-SA-4.0.txt`.
- Fonts: Noto Sans JP (SIL OFL 1.1, `NotoSansJP-LICENSE.txt`); an optional
  `msgothic.ttc` supplied by the user takes priority. Bundled runtime libraries
  retain their own licenses.
---

*AI disclosure: Parts of this H700 port's code, documentation, and release packaging were developed with assistance from AI coding agents under maintainer review and testing.*
