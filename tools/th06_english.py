#!/usr/bin/env python3
"""Build a native English override tree for the TH06 H700 port.

The port reads game files through FileSystem::OpenPath, which can prefer files in
an `english/` directory (see the `english` branch).  This tool:

1. extracts the Japanese msg*.dat / ending / image entries from the user's own
   TH06 DAT archives;
2. applies the thpatch `lang_en` msg diffs (the same data thcrap uses at runtime)
   and writes English msg*.dat files;
3. copies the English UI/texture overrides (ascii.png, front.png, title/select/
   result/staff images) into the same tree.

The generated tree is git-ignored and is not part of the source archive. Release
packages that ship a pre-generated copy must include the THPatch lang_en CC BY-SA 4.0
attribution/licence texts (see ENGLISH.md and the release packages' licenses/
directory).
"""

import argparse
import glob
import json
import os
import re
import shutil
import struct
import sys

try:
    from PIL import Image
except ImportError:
    Image = None

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from th06_pbg3 import Archive  # noqa: E402

MSG_TAG_RE = re.compile(r"<[^>]*>")

SKIP_IMAGE_OVERRIDES = set()

REPLACEMENTS = {
    "\u2026": "...",
    "\u2014": "-",
    "\u2013": "-",
    "\u2019": "'",
    "\u2018": "'",
    "\u201c": '"',
    "\u201d": '"',
    "\u00ef": "i",
    "\u00e9": "e",
    "\u00e8": "e",
    "\u00e0": "a",
    "Vlad \u00c8\u0161epe\u00c8\u2122": "Vlad Tepes",
    "L\u00c3\u00a6vateinn": "Laevateinn",
}

# A few line-1 updates carry the same sentence as a translated line; the patch
# key is on the preceding box.  This one survives because non-text opcodes sit
# between the two commands.
MANUAL_LINE_TRANSLATIONS = {
    "\u306f\u3001\u3053\u3053\u306e\u4e3b\u4eba\u3058\u3083\u306a\u3055\u305d\u3046\u306d": "of the house either.",
}


def _tag_text(match):
    inner = match.group(0)[1:-1]
    if "$" not in inner:
        return ""
    fields = inner.split("$")
    # Ending color tags look like <c$Reimu:$12345678>; the text follows the tag.
    if re.fullmatch(r"[0-9a-fA-F]{8}\"?", fields[-1]):
        return ""
    # thcrap tags are <tag$TEXT> or <tag$TEXT$REF>: TEXT is what is displayed and
    # REF is only a width reference (e.g. the boss name <c$Rumia$Youkai of the Dusk>
    # is centred under the title).  Taking the last field showed the title twice.
    return fields[1]


def clean_text(text):
    text = MSG_TAG_RE.sub(_tag_text, text)
    text = text.replace("\r", " ").replace("\n", " ")
    for old, new in REPLACEMENTS.items():
        text = text.replace(old, new)
    return text


def encode_text(text):
    """TH06 stores CP932 strings; the port converts CP932 to UTF-8 for drawing."""
    cleaned = clean_text(text)
    try:
        data = cleaned.encode("cp932")
    except UnicodeEncodeError:
        data = cleaned.encode("cp932", "replace")
    return data[:250]


def parse_msg(data):
    if len(data) < 4:
        raise ValueError("msg file too short")
    count = struct.unpack_from("<I", data, 0)[0]
    if count == 0 or count > 0x1000:
        raise ValueError(f"unreasonable entry count {count}")
    header = 4 + 4 * count
    if header > len(data):
        raise ValueError("msg header out of range")
    offsets = list(struct.unpack_from(f"<{count}I", data, 4))
    commands = []
    pos = header
    while pos + 4 <= len(data):
        time, kind, length = struct.unpack_from("<HBB", data, pos)
        if pos + 4 + length > len(data):
            break
        commands.append(
            {
                "pos": pos,
                "time": time,
                "type": kind,
                "data": data[pos + 4:pos + 4 + length],
                "entry": 0,
            }
        )
        pos += 4 + length
        if time == 0 and kind == 0:
            # End of an entry; following data is the next entry.
            pass
    return count, offsets, commands


def assign_entries(commands, offsets):
    entry = 0
    for command in commands:
        for index, offset in enumerate(offsets):
            if command["pos"] == offset:
                entry = index
                break
        command["entry"] = entry


def hard_line_body(template, line_index, text):
    side = struct.unpack_from("<H", template, 0)[0]
    encoded = encode_text(text)
    while encoded and len(encoded) > 250:
        encoded = encoded[:-1]
    # Avoid ending on a CP932 lead byte.
    while encoded and 0x81 <= encoded[-1] <= 0xFC and not (0x40 <= encoded[-1] <= 0x7E):
        encoded = encoded[:-1]
    body = struct.pack("<HH", side, line_index) + encoded + b"\0"
    if len(body) > 255:
        body = body[:255]
    return body


def manual_line_override(body):
    if len(body) < 4:
        return body
    text = body[4:].split(b"\0", 1)[0]
    try:
        japanese = text.decode("cp932")
    except UnicodeDecodeError:
        return body
    replacement = MANUAL_LINE_TRANSLATIONS.get(japanese)
    if replacement is None:
        return body
    side, line_index = struct.unpack_from("<HH", body, 0)
    return hard_line_body(body, line_index, replacement)


def patch_msg(data, diff):
    count, offsets, commands = parse_msg(data)
    assign_entries(commands, offsets)

    output = []
    counters = {}
    index = 0
    while index < len(commands):
        command = commands[index]
        if command["type"] in (3, 8):
            end = index
            while end + 1 < len(commands):
                nxt = commands[end + 1]
                if (
                    nxt["type"] != command["type"]
                    or nxt["entry"] != command["entry"]
                ):
                    break
                # A hard line with linenum 0 always starts a new box.  Later
                # line-1 commands (even at a different time) continue the same
                # box and consume the next translated line.
                linenum = struct.unpack_from("<H", nxt["data"], 2)[0]
                if linenum == 0:
                    break
                end += 1
            group = commands[index:end + 1]
            entry = command["entry"]
            suffix = "h1" if command["type"] == 8 else ""
            counter_key = (entry, command["time"], command["type"])
            box_index = counters.get(counter_key, 0)
            counters[counter_key] = box_index + 1
            key = f"{command['time']}_{suffix}_{box_index}" if suffix else f"{command['time']}_{box_index}"
            diff_entry = diff.get(str(entry))
            lines = None
            if isinstance(diff_entry, dict):
                slot = diff_entry.get(key)
                if isinstance(slot, dict):
                    lines = slot.get("lines")
            if isinstance(lines, list) and lines:
                for line_index, line in enumerate(lines):
                    source = group[min(line_index, len(group) - 1)]
                    template = source["data"]
                    output.append(
                        {
                            "time": source["time"],
                            "type": command["type"],
                            "body": hard_line_body(template, line_index, line),
                            "entry": entry,
                            "orig_pos": source["pos"],
                        }
                    )
            else:
                for item in group:
                    output.append(
                        {
                            "time": item["time"],
                            "type": item["type"],
                            "body": manual_line_override(item["data"]),
                            "entry": entry,
                            "orig_pos": item["pos"],
                        }
                    )
            index = end + 1
        else:
            output.append(
                {
                    "time": command["time"],
                    "type": command["type"],
                    "body": command["data"],
                    "entry": command["entry"],
                    "orig_pos": command["pos"],
                }
            )
            index += 1

    header_size = 4 + 4 * count
    cursor = header_size
    for item in output:
        item["offset"] = cursor
        cursor += 4 + len(item["body"])

    new_offsets = []
    for offset in offsets:
        candidates = [item["offset"] for item in output if item["orig_pos"] >= offset]
        new_offsets.append(min(candidates) if candidates else cursor)

    out = bytearray()
    out += struct.pack("<I", count)
    out += struct.pack(f"<{count}I", *new_offsets)
    for item in output:
        body = item["body"]
        if len(body) > 255:
            raise ValueError("command body too long")
        out += struct.pack("<HBB", item["time"], item["type"], len(body))
        out += body
    return bytes(out)


def extract_entry(archive, name):
    for entry in archive.entries:
        if entry["name"] == name:
            return archive.read(entry)
    return None


def find_dat(game_dir, suffix):
    matches = glob.glob(os.path.join(game_dir, "*" + suffix))
    return matches[0] if matches else None


def collect_alpha_names(game_dir):
    """Return the *_a.png names that the game will request for these textures."""
    names = set()
    for dat in glob.glob(os.path.join(game_dir, "*.DAT")):
        archive = Archive(dat)
        for entry in archive.entries:
            name = entry["name"]
            if name.lower().endswith("_a.png"):
                names.add(name)
    return names


def write_alpha_masks(out_dir, image_names, alpha_names):
    """Build English alpha masks from the PNG alpha channel.

    TH06 does not use the base texture's alpha.  It loads a separate *_a.png and
    copies its red channel into the texture alpha, so an English base image with
    the Japanese mask clips and holes the new glyphs.
    """
    if Image is None:
        print("  WARNING: Pillow is unavailable; alpha masks were not generated")
        return 0

    written = 0
    for name in image_names:
        stem, ext = os.path.splitext(name)
        if ext.lower() not in (".png", ".jpg", ".jpeg"):
            continue
        mask_name = stem + "_a.png"
        if mask_name not in alpha_names:
            continue
        src = os.path.join(out_dir, name)
        image = Image.open(src)
        if image.mode not in ("RGBA", "LA"):
            print(f"  {name}: no alpha channel, mask skipped")
            continue
        alpha = image.getchannel("A")
        # LoadTextureAlphaChannel reads byte 0 of the mask (red).
        mask = Image.merge("RGB", (alpha, alpha, alpha))
        mask.save(os.path.join(out_dir, mask_name), compress_level=9)
        written += 1
    return written


def write_spells(patch_dir, out_dir):
    """Write id<TAB>CP932-name lines from lang_en/th06/spells.js."""
    path = os.path.join(patch_dir, "th06", "spells.js")
    if not os.path.isfile(path):
        print("  spells.js: missing, enemy spell names stay Japanese")
        return 0
    with open(path, encoding="utf-8") as f:
        spells = json.load(f)
    lines = []
    for key, value in spells.items():
        try:
            spell_id = int(key)
        except ValueError:
            continue
        encoded = encode_text(value)
        lines.append((spell_id, str(spell_id).encode("ascii") + b"\t" + encoded))
    lines.sort()
    with open(os.path.join(out_dir, "spells.dat"), "wb") as f:
        for _, line in lines:
            f.write(line + b"\n")
    print(f"  spells.dat: {len(lines)} enemy spell names")
    return len(lines)


def build(game_dir, patch_dir, out_dir):
    os.makedirs(out_dir, exist_ok=True)

    st_dat = find_dat(game_dir, "ST.DAT")
    if not st_dat:
        raise SystemExit("ST.DAT not found in game dir")
    st_archive = Archive(st_dat)
    msg_patches = os.path.join(patch_dir, "th06")
    patched_msgs = 0
    for number in range(1, 8):
        name = f"msg{number}.dat"
        source = extract_entry(st_archive, name)
        if source is None:
            print(f"  {name}: not in ST.DAT, skipped")
            continue
        diff_path = os.path.join(msg_patches, name + ".jdiff")
        if not os.path.isfile(diff_path):
            print(f"  {name}: no English diff, copied original")
            with open(os.path.join(out_dir, name), "wb") as f:
                f.write(source)
            continue
        with open(diff_path, encoding="utf-8") as f:
            diff = json.load(f)
        result = patch_msg(source, diff)
        with open(os.path.join(out_dir, name), "wb") as f:
            f.write(result)
        print(f"  {name}: {len(source)} -> {len(result)} bytes")
        patched_msgs += 1

    # Copy the image overrides that match game entry names.
    images = 0
    image_names = []
    for path in sorted(glob.glob(os.path.join(msg_patches, "*"))):
        ext = os.path.splitext(path)[1].lower()
        if ext in (".png", ".jpg", ".jpeg"):
            name = os.path.basename(path)
            if name in SKIP_IMAGE_OVERRIDES:
                continue
            shutil.copy2(path, os.path.join(out_dir, name))
            image_names.append(name)
            images += 1

    alpha_names = collect_alpha_names(game_dir)
    masks = write_alpha_masks(out_dir, image_names, alpha_names)
    spells = write_spells(patch_dir, out_dir)
    print(f"copied {images} image overrides, {masks} alpha masks, patched {patched_msgs} msg files, {spells} spell names")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game-dir", required=True, help="TH06 install directory with the six DATs")
    parser.add_argument(
        "--patch-dir",
        default=os.path.join("thcrap", "repos", "thpatch", "lang_en"),
        help="thpatch lang_en directory",
    )
    parser.add_argument("--out", default="english", help="output override directory")
    args = parser.parse_args(argv)
    build(args.game_dir, args.patch_dir, args.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
