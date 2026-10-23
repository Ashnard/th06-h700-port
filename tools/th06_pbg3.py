#!/usr/bin/env python3
"""Minimal PBG3 reader for Touhou 6 DAT archives.

The format is the bit-packed PBG3 used by the TH06 decompilation:
header ("PBG3", varint entry count, varint file-table offset), a bit-packed
entry table, and per-entry LZSS-compressed data.  This tool is read-only and
is meant for inspecting the original game data and building test fixtures.
"""

import argparse
import os
import struct
import sys


class BitReader:
    def __init__(self, data, offset=0):
        self.data = data
        self.byte = offset
        self.mask = 0x80

    def read_bit(self):
        if self.byte >= len(self.data):
            return 0
        value = 1 if (self.data[self.byte] & self.mask) else 0
        self.mask >>= 1
        if self.mask == 0:
            self.mask = 0x80
            self.byte += 1
        return value

    def read_int(self, bits):
        value = 0
        for _ in range(bits):
            value = (value << 1) | self.read_bit()
        return value

    def read_varint(self):
        header = (self.read_bit() << 1) | self.read_bit()
        return self.read_int(8 * (header + 1))

    def read_magic(self):
        value = 0
        for shift in range(0, 32, 8):
            value |= self.read_int(8) << shift
        return value

    def read_string(self, limit=256):
        out = bytearray()
        for _ in range(limit):
            c = self.read_int(8)
            if c == 0:
                return out.decode("shift_jis", "replace")
            out.append(c)
        raise ValueError("unterminated filename")

    def align(self):
        if self.mask != 0x80:
            self.mask = 0x80
            self.byte += 1


def lzss_decompress(raw, output_size, expected_checksum=None):
    out = bytearray()
    table = bytearray(0x2000)
    head = 1
    mask = 0x80
    pos = 0
    current = 0
    checksum = 0

    def fetch():
        nonlocal current, checksum, pos
        if mask == 0x80:
            current = raw[pos] if pos < len(raw) else 0
            if pos < len(raw):
                pos += 1
            checksum += current

    def next_bit():
        nonlocal mask
        mask >>= 1
        if mask == 0:
            mask = 0x80

    def read_bits(count):
        value = 0
        for _ in range(count):
            fetch()
            value = (value << 1) | (1 if (current & mask) else 0)
            next_bit()
        return value

    while True:
        fetch()
        opcode = current & mask
        next_bit()
        if opcode:
            value = read_bits(8)
            out.append(value)
            table[head] = value
            head = (head + 1) & 0x1FFF
        else:
            offset = read_bits(13)
            if offset == 0:
                break
            length = read_bits(4) + 3
            for i in range(length):
                value = table[(offset + i) & 0x1FFF]
                out.append(value)
                table[head] = value
                head = (head + 1) & 0x1FFF
        if len(out) > output_size + 0x1000:
            raise ValueError("LZSS output overrun")

    if len(out) != output_size:
        raise ValueError(f"LZSS size mismatch: {len(out)} != {output_size}")
    if expected_checksum is not None and checksum != expected_checksum:
        raise ValueError(f"LZSS checksum mismatch: {checksum:#x} != {expected_checksum:#x}")
    return bytes(out)


class Archive:
    def __init__(self, path):
        self.path = path
        with open(path, "rb") as f:
            self.data = f.read()
        reader = BitReader(self.data)
        if reader.read_magic() != 0x33474250:
            raise ValueError(f"{path}: not a PBG3 archive")
        self.count = reader.read_varint()
        self.table_offset = reader.read_varint()
        reader.byte = self.table_offset
        reader.mask = 0x80
        self.entries = []
        for index in range(self.count):
            entry = {
                "index": index,
                "unk2": reader.read_varint(),
                "unk1": reader.read_varint(),
                "checksum": reader.read_varint(),
                "offset": reader.read_varint(),
                "size": reader.read_varint(),
                "name": reader.read_string(),
            }
            next_offset = None
            self.entries.append(entry)
        for index, entry in enumerate(self.entries):
            end = (
                self.entries[index + 1]["offset"]
                if index + 1 < len(self.entries)
                else self.table_offset
            )
            entry["raw_size"] = end - entry["offset"]

    def read(self, entry):
        raw = self.data[entry["offset"]:entry["offset"] + entry["raw_size"]]
        return lzss_decompress(raw, entry["size"], entry["checksum"])


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive")
    parser.add_argument("--extract", metavar="DIR")
    parser.add_argument("--only", nargs="*")
    args = parser.parse_args(argv)

    archive = Archive(args.archive)
    print(f"{args.archive}: {archive.count} entries, table at {archive.table_offset:#x}")
    names = set(args.only) if args.only else None
    for entry in archive.entries:
        print(f"{entry['index']:3d} {entry['size']:9d} {entry['raw_size']:9d} {entry['name']}")
        if args.extract and (names is None or entry["name"] in names):
            data = archive.read(entry)
            path = os.path.join(args.extract, entry["name"].replace("/", os.sep))
            os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
            with open(path, "wb") as f:
                f.write(data)
    return 0


if __name__ == "__main__":
    sys.exit(main())
