# TH06 H700 port — progress and validation status

## Current status

- **Current release:** 2.0 English in workspace `releases/th06-2.0/`; earlier
  `releases/th06-1.0/` remains the unchanged Japanese 1.0 baseline.
- **Repository:** branch `english`; annotated tag `v2.0` at code commit
  `561946e4bce1da43d003d62936e8806488a1f1ab`; `h700-port` tag `v1.0` is the
  frozen Japanese baseline. Source archive `th06-2.0-source.tar.gz` is from
  `english` at `d9a5b30f0506a1236429f5254029a56c8da44464` (v2.0 + docs/licensing
  + upstream portable PR #542); later branch commits are documentation-only.
- **Binary:** `th06.aarch64`, 2,107,936 bytes, ELF64 AArch64 PIE, max
  `GLIBC_2.34`, SHA-256 prefix `2940764d7af951ee` (full hash in release README
  and `SHA256SUMS.txt`). All four 2.0 packages carry the same binary and the
  same 54-file `english/` tree.
- **Validation:** 1.0 Japanese baseline was hardware-validated; the 2.0 English
  release is rebuilt with the upstream PR #542 fixes and packaged in clean
  NextUI/muOS and local-only test packages. The muOS/Knulli 2.0 package is not
  device-validated in this workspace.

## Implemented features (2.0 and retained 1.0 work)

- Native H700 aarch64 SDL2/OpenGL port with 4:3 letterboxing and GLES2-safe
  NPOT texture wrapping; Back/Start/Guide clean-exit handling that saves the
  config on shutdown.
- Optional native English translation layer, no thcrap runtime: `english/`
  overrides archive entries via `FileSystem::OpenPath` (dialogue
  `msg1.dat`..`msg7.dat`, menus/UI images, endings format not yet generated,
  `spells.dat` with 64 enemy spell names). Removing `english/` restores
  Japanese behavior.
- TH06 English details: patched dialogue box grouping (line-1 updates stay in
  the English box across later timestamps/non-text opcodes), generated
  `*_a.png` alpha masks for UI/texture overrides, Aroania bold English text
  with MS Gothic/Noto fallback for Japanese symbols, full glyph-box copy to
  avoid descender clipping, dialogue font scaling to fit the 256-wide sprite,
  CP932 output with display-tag reduction.
- Retained 1.0 fixes: WAV loop tables read from `紅魔郷MD.DAT` (external
  `bgm/*.pos` optional), stereo BGM with 1024-sample device buffer / 2048-frame
  queue and 2x gain/clamping; audio teardown fix; clean shutdown/config save.
- Upstream PR #542 fixes in 2.0 rebuild: replay date month display
  (`tm_mon + 1`) and result-screen completion progress denominators by
  difficulty.

## Validation history

| Release | Status | Notes |
|---|---|---|
| `th06-1.0` | Japanese baseline; hardware-validated | Release folder remains unchanged. |
| `th06-2.0` | Current English release | Native THPatch English translation, alpha masks, 64 spell names, Aroania/Noto, upstream PR #542 fixes; clean NextUI/muOS packages + local test packages; muOS/Knulli not device-validated. |

## Known limitations / backlog

- Endings (`end*.end` / TH06 ending format) are not translated yet.
- Character-select title/name overlap remains because the original Japanese
  fixed positions are tight for the English title.
- Title-screen ring/subtitle layout is the original composition.
- A remaining coverage pass should compare untranslated `msg` slots against
  THPatch (only intentional non-ASCII hard-line symbols should remain).
- muOS/Knulli 2.0 has not been device-validated; clean packages require the
  user's own Japanese v1.02h DATs and do not include game data/BGM/MS Gothic.

## Release workflow after validation

When a device test passes or reports an issue, update
[PROGRESS.md](PROGRESS.md) and the release documentation with the result. Fixes
go into a new version folder and tag; prior release folders remain unchanged.
Docs-only updates rebuild/repack release documentation as needed and sync only
the changed files to the device while preserving user data and without
launching the transferred build.
