#!/usr/bin/env python3
"""Compare the text each built function uses with the original library's.

The instruction matcher only checks that a function refers to some text, not
what the text says. This lists functions whose text the original lacks.
Tables of text are stored differently, so functions that use one may be listed.
"""
import argparse
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from inventory import IMAGE

ARCHIVE = ROOT / "target/cpp/reconstruction/libxp2.a"
LEA = re.compile(rb"[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]", re.S)
SOURCE_SUFFIXES = (b".cpp", b".h", b".inl", b".hpp")
RELA, SYMTAB, DYNSYM, FUNCTION = 4, 2, 11, 2


def read_text(data, start):
    end = data.find(b"\0", start, start + 3000)
    if end < 0 or any(byte < 32 and byte not in b"\t\n\r" or byte == 127 for byte in data[start:end]):
        return None
    return data[start:end]


def sections(data):
    offset, = struct.unpack_from("<Q", data, 40)
    count, names = struct.unpack_from("<HH", data, 60)
    headers = [struct.unpack_from("<IIQQQQIIQQ", data, offset + 64 * i) for i in range(count)]
    base = headers[names][4]
    return headers, [data[base + h[0]:data.index(b"\0", base + h[0])].decode() for h in headers]


class Original:
    def __init__(self, path):
        self.data = data = path.read_bytes()
        offset, = struct.unpack_from("<Q", data, 32)
        count, = struct.unpack_from("<H", data, 56)
        segments = [struct.unpack_from("<IIQQQQQQ", data, offset + 56 * i) for i in range(count)]
        self.segments = [(s[3], s[5], s[2]) for s in segments if s[0] == 1]
        self.sizes = {}
        for header in sections(data)[0]:
            if header[1] not in (SYMTAB, DYNSYM):
                continue
            for i in range(header[5] // 24):
                _, info, _, _, value, size = struct.unpack_from("<IBBHQQ", data, header[4] + 24 * i)
                if info & 15 == FUNCTION and size:
                    self.sizes[value] = max(size, self.sizes.get(value, 0))

    def offset(self, address):
        for start, size, offset in self.segments:
            if start <= address < start + size:
                return address - start + offset
        return None

    def texts(self, rva):
        start = self.offset(rva)
        body = self.data[start:start + self.sizes[rva]]
        found = set()
        for match in LEA.finditer(body):
            end = match.start() + 7
            if end > len(body):
                continue
            target = self.offset(rva + end + struct.unpack_from("<i", body, end - 4)[0])
            if target is not None:
                found.add(read_text(self.data, target))
        return found - {None}


def objects(path):
    data = path.read_bytes()
    if data[:4] == b"\x7fELF":
        yield data
        return
    at = 8
    while at < len(data):
        size = int(data[at + 48:at + 58])
        member = data[at + 60:at + 60 + size]
        if member[:4] == b"\x7fELF":
            yield member
        at += 60 + size + size % 2


def built_texts(data):
    headers, names = sections(data)
    for header in headers:
        if header[1] != RELA or not names[header[7]].startswith(".text._Z"):
            continue
        symbols, found = headers[header[6]][4], set()
        for i in range(header[5] // 24):
            _, info, addend = struct.unpack_from("<QQq", data, header[4] + 24 * i)
            _, _, _, section, value, _ = struct.unpack_from("<IBBHQQ", data, symbols + 24 * (info >> 32))
            if 0 < section < len(names) and names[section].startswith(".rodata.str"):
                pc_relative = 4 if info & 0xFFFFFFFF in (2, 4) else 0
                found.add(read_text(data, headers[section][4] + value + addend + pc_relative))
        yield names[header[7]][len(".text."):], found - {None}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", nargs="*", type=Path, default=[ARCHIVE], help="objects or archives")
    parser.add_argument("--image", type=Path, default=IMAGE, help="pinned libGameCore_XP2.so")
    args = parser.parse_args()
    original = Original(args.image)
    ports = {}
    for line in (ROOT / "data/ports.tsv").read_text().splitlines():
        fields = line.split("\t")
        if len(fields) > 3 and fields[0].startswith("0x"):
            ports.setdefault(fields[3], (int(fields[0], 16), fields[1]))
    checked, wrong = set(), {}
    for path in args.files:
        for data in objects(path):
            for symbol, texts in built_texts(data):
                if symbol not in ports or ports[symbol][0] not in original.sizes:
                    continue
                rva, source = ports[symbol]
                checked.add(rva)
                extra = {t for t in texts - original.texts(rva) if t and not t.endswith(SOURCE_SUFFIXES)}
                if extra:
                    wrong[rva] = source, sorted(extra)
    print(f"{len(checked)} functions, {len(wrong)} with text the original lacks")
    for rva, (source, extra) in sorted(wrong.items()):
        print(f"{rva:#x} {source}")
        for text in extra[:5]:
            print("   ", text.decode("utf-8", "replace")[:100])


if __name__ == "__main__":
    main()
