# TH06 H700 release notes (2.0 English)

Current release: **2.0 English** — workspace folder `releases/th06-2.0/`.
- Repository: branch `english`; annotated tag `v2.0` at code commit
  `561946e4bce1da43d003d62936e8806488a1f1ab`; `h700-port` tag `v1.0` is the
  frozen Japanese 1.0 baseline.
- Source archive: `th06-2.0-source.tar.gz` from `english` at
  `d9a5b30f0506a1236429f5254029a56c8da44464` (v2.0 plus docs/licensing and
  upstream portable PR #542 fixes; no game data, generated `english/` tree or
  font).
- Release binary: `th06.aarch64`, 2,107,936 bytes, ELF64 AArch64 PIE, max
  `GLIBC_2.34`, SHA-256 prefix `2940764d7af951ee` (full hash in the release
  README and `SHA256SUMS.txt`).

## In the release folder
- Clean, publishable packages: `th06-nextui.zip` (NextUI/BaseOS; no bundled
  SDL2) and `th06-muos.zip` (muOS/Knulli; bundled SDL2 stack).
- `th06-2.0-source.tar.gz`, `README.md`, `VERSION`, `screenshot.jpg`,
  `SHA256SUMS.txt`.
- Internal test packages are local-only and are not included in the release
  folder.

## Changelog
- Added optional native THPatch `lang_en` English translation layer (no thcrap
  runtime): patched `msg1`..`msg7` dialogue, menus/UI images with generated
  `*_a.png` alpha masks, 64 English enemy spell names (`spells.dat`), Aroania
  bold English text with Noto/MS Gothic fallback, and dialogue font fit for the
  256 px text sprite. Removing `english/` restores Japanese.
- Retained 1.0 H700 port fixes: WAV loop tables read from `紅魔郷MD.DAT`
  (external `.pos` optional), stereo BGM mixing/buffer/queue, clean shutdown and
  config save, audio teardown fix, GLES2-safe NPOT handling.
- Upstream portable PR #542 fixes: replay date month display and result-screen
  completion progress by difficulty.
- Known limits: endings are not translated yet; character-select title/name
  and title ring/subtitle use the original layout; muOS/Knulli is not
  device-validated.

## User setup and documentation
See [README.md](README.md) for what to bring and NextUI/BaseOS/muOS/Knulli setup.
Build and toolchain details: [BUILDING.md](BUILDING.md); translation generator:
[ENGLISH.md](ENGLISH.md); validation history and limitations:
[PROGRESS.md](PROGRESS.md).
