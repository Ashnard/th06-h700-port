# TH06 H700 port — progress and validation status

## Current status

- **Current release:** 2.1 English (refreshed) in workspace
  `releases/th06-2.1/`; earlier `releases/th06-2.0/` and `releases/th06-1.0/`
  remain unchanged.
- **Repository:** branch `english`; annotated tag `v2.1`
  (`91aaa1aee9377a8bf968d165707f9e2bb740af67`, original code commit
  `2df0cc6ab6442571edccd82b9612ff4ec5cdd663`); the 2.1 refresh adds
  boss-caption fix commit `30de2659f4f18fef3b0401900dd695f4e9f66975`.
  `h700-port` tag `v1.0` is the frozen Japanese baseline. Source archive
  `th06-2.1-source.tar.gz` is from `english` at the release documentation
  commit `49f375a022dfa43f583d9311ae67aba88781aab0` following `30de265`.
- **Binary:** `th06.aarch64`, 2,129,888 bytes, ELF64 AArch64 PIE, max
  `GLIBC_2.34`, SHA-256
  `ddec422a0a8a91b9160ff7ca138c92d79252b9dbbae06e8015aa8c68fd4a8d16`.
  Both refreshed 2.1 packages carry the same binary and the same 54-file
  `english/` tree (with regenerated `msg1.dat`..`msg7.dat`).
- **Validation:** 1.0 Japanese baseline was hardware-validated; the 2.0 English
  release was rebuilt with the upstream PR #542 fixes. The refreshed 2.1 H700
  binary (translated boss-intro caption fix on top of the font renderer and
  hiscore/replay name overflow fixes) was tested on device and confirmed
  working by the maintainer. The muOS/Knulli 2.1 package is not device-validated
  in this workspace.

## Implemented features (2.1, 2.0 and retained 1.0 work)

- Native H700 aarch64 SDL2/OpenGL port with 4:3 letterboxing and GLES2-safe
  NPOT texture wrapping; Back/Start/Guide clean-exit handling that saves the
  config on shutdown.
- Optional native English translation layer, no thcrap runtime: `english/`
  overrides archive entries via `FileSystem::OpenPath` (dialogue
  `msg1.dat`..`msg7.dat`, menus/UI images, endings format not yet generated,
  `spells.dat` with 64 enemy spell names). Removing `english/` restores
  Japanese behavior.
- 2.1 boss-intro caption fix: thcrap `<tag$TEXT$REF>` tags now display TEXT
  (the character name) with REF used only for layout; `msg1.dat`..`msg7.dat`
  were regenerated. `AnmManager::DrawStringCenteredUnder` and
  `TextHelper::RenderEnglishTextToTexture` centre the line-1 boss name under
  the right-aligned line-0 title using the reference width.
- 2.1 English text renderer: same TH07/TH08-style bold 26 px MS Gothic/Noto
  Sans JP renderer as the other H700 ports, with full outline, auto-fit,
  alignment, 0.72x horizontal dialogue compression and a full glyph-box copy
  to avoid descender clipping. Aroania is no longer used or shipped; the
  Japanese path remains unchanged.
- 2.1 crash fixes: `ResultScreen::replayName` widened to 9 bytes and copied
  with `snprintf`; `ReplayManager::SaveReplay` copies at most 8 bytes into the
  fixed 8-byte `ReplayHeader::name` (file format unchanged); replay list name
  display is bounded with `%8.8s`.
- TH06 English details retained from 2.0: patched dialogue box grouping
  (line-1 updates stay in the English box across later timestamps/non-text
  opcodes), generated `*_a.png` alpha masks for UI/texture overrides, CP932
  output with display-tag reduction.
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
| `th06-2.0` | Superseded English release | Native THPatch English translation, alpha masks, 64 spell names, Aroania/Noto, upstream PR #542 fixes; clean NextUI/muOS packages; muOS/Knulli not device-validated. Folder remains unchanged. |
| `th06-2.1` | Current English release (refreshed); H700 binary tested working | Adds the TH07/TH08-style bold 26 px MS Gothic/Noto English renderer (Aroania removed), hiscore/name-entry and replay name overflow fixes, and the boss-intro caption fix (character name centred under the boss title; regenerated `msg1`..`msg7`). Maintainer confirmed the refreshed H700 binary works on device; muOS/Knulli not device-validated. |

## Known limitations / backlog

- Endings (`end*.end` / TH06 ending format) are not translated yet.
- Character-select title/name overlap remains because the original Japanese
  fixed positions are tight for the English title.
- Title-screen ring/subtitle layout is the original composition.
- A remaining coverage pass should compare untranslated `msg` slots against
  THPatch (only intentional non-ASCII hard-line symbols should remain).
- muOS/Knulli 2.1 has not been device-validated; clean packages require the
  user's own Japanese v1.02h DATs and do not include game data/BGM/MS Gothic.

## Release workflow after validation

When a device test passes or reports an issue, update
[PROGRESS.md](PROGRESS.md) and the release documentation with the result. Fixes
go into a new version folder and tag; prior release folders remain unchanged.
Docs-only updates rebuild/repack release documentation as needed and sync only
the changed files to the device while preserving user data and without
launching the transferred build.
