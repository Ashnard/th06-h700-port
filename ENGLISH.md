# TH06 native English translation (branch `english`)

This branch brings the THPatch `lang_en` translation to the native H700 port
without requiring thcrap at runtime. The source tree contains only code and
documentation; the pre-generated English override tree shipped in release packages
is covered by the licensing notes below.

## How it works

The port keeps loading the user's own `紅魔郷*.DAT` files. `FileSystem::OpenPath` now
prefers a file in `english/` over the matching PBG3 archive entry:

```text
english/msg1.dat      -> overrides msg1.dat from 紅魔郷ST.DAT
english/ascii.png     -> overrides ascii.png from 紅魔郷IN.DAT
english/end00.end     -> overrides end00.end from 紅魔郷ED.DAT
```

If `english/` is absent, the port behaves exactly like 1.0. Removing the folder
disables the translation; no rebuild is needed.

## Generating the override tree

Release 2.1 renders English text with the same TH07/TH08-style bold 26 px MS Gothic/Noto
Sans JP renderer used by the other H700 ports; Aroania is no longer used or shipped.

The English text is the THPatch `lang_en` patch (the same data thcrap applies at
runtime). The generator extracts the Japanese `msg*.dat` files from the user's DATs,
applies the patch's JSON diffs, and copies the English image overrides:

```sh
python3 tools/th06_english.py \
  --game-dir "/path/to/Touhou 6" \
  --patch-dir "/path/to/thcrap/repos/thpatch/lang_en" \
  --out "/path/to/th06/english"
```

`--patch-dir` is the `thpatch/lang_en` folder from a thcrap installation. The generated
`english/` tree is git-ignored and is not committed to the source repository or included
in source archives. Release packages ship a pre-generated copy of this tree; anyone
redistributing it must keep the attribution and licence files from `licenses/`
(`TH06-English-NOTICE.txt` and `TH06-English-CC-BY-SA-4.0.txt`) together with the
generated files. See "Credits and licensing" below.

## Status

- `msg1.dat`..`msg7.dat` are patched from the THPatch `msg*.dat.jdiff` files. A TH06
  box continues until the next hard line with `linenum == 0`, so later line-1 updates
  (even at different timestamps / across non-text opcodes) consume the next translated
  line. This removes the Japanese second-row leftovers.
- The English UI/texture overrides (`ascii.png`, `front.png`, title/select/result/staff
  images) are copied.
- **Alpha masks:** for every overridden PNG that has a matching `*_a.png` in the game
  archives, the generator writes an English mask from the PNG alpha channel. TH06 copies
  that mask's red channel into the texture alpha; without it the Japanese mask clips the
  English glyphs and panels.
- **Enemy spell names:** `spells.dat` is generated from `lang_en/th06/spells.js`. The
  port maps the ECL `spellcardId` to the English name for the boss bar and result record.
- **English text renderer (2.1):** when `english/` is active, text is drawn with the
  same TH07/TH08-style renderer as the other H700 ports: bold 26 px glyphs from
  `msgothic.ttc` when supplied, otherwise the bundled `NotoSansJP-Regular.ttf`, with
  full outline, auto-fit, alignment and 0.72x horizontal dialogue compression.
  `AnmManager::DrawDialogueText` handles the message boxes; other formatted UI text
  uses the same renderer through `DrawVmTextFmt`, `DrawStringFormat` and
  `DrawStringFormat2`. Removing `english/` restores the original 15 px Japanese text
  path. The renderer copies the full painted glyph box so descenders are not clipped.
- **Boss-intro captions (2.1 refresh):** thcrap `<tag$TEXT$REF>` tags are parsed as
  TEXT, with REF used only as a layout width. For example
  `<c$Rumia$Youkai of the Dusk>` displays `Rumia` under the title `Youkai of the
  Dusk` instead of repeating the title; `msg1.dat`..`msg7.dat` were regenerated.
  `AnmManager::DrawStringCenteredUnder` and the `alignReference` path in
  `TextHelper::RenderEnglishTextToTexture` centre the line-1 boss name beneath the
  right-aligned line-0 title, matching the original layout.
- **Endings (`end*.end`) are not generated yet.** They use a different line/`@` format
  and the TH06 ending diff; this is the next piece.
- The dialogue line-1 updates are now translated through the box grouping; the only
  non-ASCII hard-line text left is the intentional `←` and `♪`. A future coverage pass
  should still compare every remaining untranslated `msg` slot against THPatch.
- The character-select title/name still overlap: the Japanese fixed positions are too
  tight for the English title. The title-screen ring/subtitle layout also needs work.
- The port's text drawing converts CP932 to UTF-8, so generated lines are encoded as
  CP932. THPatch tags are reduced to their display text; for `<tag$TEXT$REF>` the
  TEXT field is displayed and REF is used only as a width reference. A few non-CP932
  characters are transliterated.

`th06_english.py` needs Pillow to generate the alpha masks; without it the tree is still
usable but the original Japanese masks will clip the English images.

## Credits and licensing

- Translation: Touhou Patch Center's English language pack `thpatch/lang_en`
  (<https://www.thpatch.net/wiki/Patch:Lang_en>, patch server
  <https://srv.thpatch.net/lang_en/>) contributors. Touhou Patch Center licenses the
  translations and images on its patch server under Creative Commons
  Attribution-ShareAlike 4.0 International (CC BY-SA 4.0,
  <https://creativecommons.org/licenses/by-sa/4.0/>).
  The generated `english/` files are modified versions of that data, converted for the
  native override loader: `msg*.dat.jdiff` diffs are applied to the user's own
  `msg*.dat` files and re-encoded as CP932 override files, `spells.js` is converted to
  `spells.dat`, and `*_a.png` alpha masks are generated from the PNG alpha channels.
- `msg` format and patch semantics: [thcrap](https://github.com/thpatch/thcrap)
  (`thcrap_tsa/src/th06_msg.cpp`, `base_tsa/th06.js`).
- Noto Sans JP Regular: SIL Open Font License 1.1 (`NotoSansJP-LICENSE.txt`,
  `NotoSansJP-OFL.txt` in release packages). It is bundled for both Japanese fallback
  and the 2.1 English text renderer; an optional user-supplied `msgothic.ttc` takes
  priority. Aroania is not used or shipped from 2.1 onward.
- The port code remains GPL-3.0; the translation assets keep their own upstream
  licence/attribution. The source archive contains no game data and no generated
  translation tree; release packages include the pre-generated tree with the notices
  in `licenses/` (`TH06-English-NOTICE.txt` and `TH06-English-CC-BY-SA-4.0.txt`).

## Testing

1. Build the branch as usual (see `BUILDING.md`).
2. Generate `english/` next to the game binary.
3. Run; the first dialogue should be English. Check the log for
   `English override : english/msg1.dat`.
4. Remove/rename `english/` to confirm the Japanese text returns.
