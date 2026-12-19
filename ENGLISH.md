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
(`TH06-English-NOTICE.txt`, `TH06-English-CC-BY-SA-4.0.txt` and
`Aroania-LICENSE.txt`) together with the generated files. See "Credits and licensing"
below.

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
- **Dialogue fit:** when `english/` is active, the message font drops from 15 to 10 so
  the longest THPatch lines fit the original 256-wide text sprite without clipping.
- **English font:** if `english/msg1.dat` and `Aroania.ttf` are present, ASCII text is
  drawn with THPatch's Aroania font in synthetic bold; strings containing Japanese use
  a bold MS Gothic/Noto fallback because Aroania has no Japanese glyphs. Removing
  `english/` restores the normal Japanese fonts. The text blit copies the full
  `fontHeight * 2 + 8` glyph box so descenders are not clipped.
- **Endings (`end*.end`) are not generated yet.** They use a different line/`@` format
  and the TH06 ending diff; this is the next piece.
- The dialogue line-1 updates are now translated through the box grouping; the only
  non-ASCII hard-line text left is the intentional `←` and `♪`. A future coverage pass
  should still compare every remaining untranslated `msg` slot against THPatch.
- The character-select title/name still overlap: the Japanese fixed positions are too
  tight for the English title. The title-screen ring/subtitle layout also needs work.
- The port's text drawing converts CP932 to UTF-8, so generated lines are encoded as
  CP932. THPatch tags (`<c$...$...>`) are reduced to their display text; a few
  non-CP932 characters are transliterated.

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
- Aroania typeface: George Douros (Unicode Fonts for Ancient Scripts), distributed
  with THPatch `nmlgc/script_latin`; the author's notice makes the fonts free for any
  use. The notice text ships as `Aroania-LICENSE.txt` in the release packages.
- The port code remains GPL-3.0; the translation assets keep their own upstream
  licence/attribution. The source archive contains no game data and no generated
  translation tree; release packages include the pre-generated tree with the notices
  in `licenses/` (`TH06-English-NOTICE.txt`, `TH06-English-CC-BY-SA-4.0.txt`,
  `Aroania-LICENSE.txt`).

## Testing

1. Build the branch as usual (see `BUILDING.md`).
2. Generate `english/` next to the game binary.
3. Run; the first dialogue should be English. Check the log for
   `English override : english/msg1.dat`.
4. Remove/rename `english/` to confirm the Japanese text returns.
