# TH06 H700 release notes (2.1 English)

Current release: **2.1 English (refreshed)** — workspace folder `releases/th06-2.1/`.
- Repository: branch `english`; annotated tag `v2.1`
  (`91aaa1aee9377a8bf968d165707f9e2bb740af67`, original code commit
  `2df0cc6ab6442571edccd82b9612ff4ec5cdd663`); the 2.1 refresh adds boss-caption
  fix commit `30de2659f4f18fef3b0401900dd695f4e9f66975`. `h700-port` tag `v1.0`
  is the frozen Japanese 1.0 baseline.
- Source archive: `th06-2.1-source.tar.gz` from `english` at the release
  documentation commit `49f375a022dfa43f583d9311ae67aba88781aab0` following `30de265` (2.1 refresh code plus documentation;
  no game data, generated `english/` tree or font files).
- Release binary: `th06.aarch64`, 2,129,888 bytes, ELF64 AArch64 PIE, max
  `GLIBC_2.34`, SHA-256
  `ddec422a0a8a91b9160ff7ca138c92d79252b9dbbae06e8015aa8c68fd4a8d16`.

## In the release folder
- Clean, publishable packages: `th06-nextui.zip` (NextUI/BaseOS; no bundled
  SDL2) and `th06-muos.zip` (muOS/Knulli; bundled SDL2 stack).
- `th06-2.1-source.tar.gz`, `README.md`, `VERSION`, `screenshot.jpg`,
  `SHA256SUMS.txt`.

## Changelog
- **2.1 refresh (boss-intro captions):**
  - `tools/th06_english.py` now reads thcrap `<tag$TEXT$REF>` tags as TEXT
    rather than the last field. Boss intro names now show `Rumia`, `Cirno`,
    `Chinese Girl`, `Patchouli Knowledge`, `Sakuya Izayoi`, `Remilia Scarlet`
    and `Flandre Scarlet` instead of repeating their titles; `msg1.dat` through
    `msg7.dat` were regenerated.
  - `AnmManager::DrawStringCenteredUnder` and the `alignReference` parameter of
    `TextHelper::RenderEnglishTextToTexture` centre the line-1 boss name under
    the right-aligned line-0 title using the reference text width, matching the
    original layout.
  - `th06.aarch64` was rebuilt with these changes; both clean packages carry the
    refreshed binary and regenerated `msg1.dat`..`msg7.dat`.
- **2.1:**
  - Fixed the hiscore/name-entry crash and replay name overflow on H700.
    `ResultScreen::replayName` is now 9 bytes (8 characters plus NUL) and is
    copied with `snprintf`; `ReplayManager::SaveReplay` copies at most 8 bytes
    into the fixed 8-byte `ReplayHeader::name` field (file format unchanged);
    replay list name display is bounded with `%8.8s`.
  - English text now uses the same TH07/TH08-style renderer as the other H700
    ports: bold 26 px MS Gothic when supplied, otherwise the bundled Noto Sans
    JP, with full outline, auto-fit, alignment and 0.72x horizontal dialogue
    compression. Aroania is no longer used or shipped; the dialogue font no
    longer drops to 10 px. The Japanese path is unchanged.
- **2.0:** Added the optional native THPatch `lang_en` English translation
  layer (no thcrap runtime): patched `msg1`..`msg7` dialogue, menus/UI images
  with generated `*_a.png` alpha masks, 64 English enemy spell names
  (`spells.dat`), dialogue font fit for the 256 px text sprite, and English
  text rendering. Removing `english/` restores Japanese.
- Retained 1.0 H700 port fixes: WAV loop tables read from `紅魔郷MD.DAT`
  (external `.pos` optional), stereo BGM mixing/buffer/queue, clean shutdown and
  config save, audio teardown fix, GLES2-safe NPOT handling.
- Retained 2.0 rebuild fixes: upstream portable PR #542 replay date month
  display and result-screen completion progress by difficulty.
- Validation: 1.0 Japanese baseline was hardware-validated; 2.0 English was
  rebuilt and packaged; the refreshed 2.1 H700 binary (boss-caption fix on top
  of the font and hiscore/replay name overflow fixes) was tested on device and
  confirmed working by the maintainer. muOS/Knulli is not device-validated.
- Known limits: endings are not translated yet; character-select title/name
  and title ring/subtitle use the original layout; muOS/Knulli is not
  device-validated.

## User setup and documentation
See [README.md](README.md) for what to bring and NextUI/BaseOS/muOS/Knulli setup.
Build and toolchain details: [BUILDING.md](BUILDING.md); translation generator:
[ENGLISH.md](ENGLISH.md); validation history and limitations:
[PROGRESS.md](PROGRESS.md).
