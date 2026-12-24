#!/usr/bin/env python3
"""Audit simulator code reconstructed from the Linux Civ6 executable.

libGameCore_XP2.so imports part of its behavior from the host executable.
Definitions reconstructed from host code carry `// Linux Civ6 VA 0x...`
immediately above them, like `// Linux XP2 RVA 0x...` for the library. Civ6 is
ET_EXEC at base 0x400000, so host addresses are virtual addresses. Prose cites
host code as `Civ6 VA 0x...`.

Each tagged address must lie inside a defined dynamic symbol of the pinned
executable. Results go to target/graph/host.tsv.
"""
import argparse
import bisect
import csv
import hashlib
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXECUTABLE = ROOT.parent / "c6-assets-linux/Civ6"
EXECUTABLE_SHA256 = "106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4"
OUT = ROOT / "target/graph/host.tsv"

TAG = re.compile(r"^\s*//\s*Linux Civ6 VA\s+(.+)")
# Earlier spellings. Use `// Linux Civ6 VA` tags or `Civ6 VA` in prose.
LEGACY = re.compile(r"Civ6(?: host| import| executable)?:? 0x|Linux Civ6(?! VA)[^\n]*0x[0-9a-fA-F]{6}")
ADDRESS = re.compile(r"0x[0-9a-fA-F]+")
# A tag line holds only addresses. Put descriptions on the following lines.
SEPARATORS = re.compile(r"(?:\s|,|->|and)*")


def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1 << 20), b""):
            digest.update(block)
    return digest.hexdigest()


def symbols(path):
    """Defined dynamic function and object symbols as sorted (start, end, name)."""
    text = subprocess.run(["nm", "-D", "-S", "-C", "--defined-only", str(path)],
                          check=True, capture_output=True, text=True).stdout
    rows = []
    for line in text.splitlines():
        parts = line.split(" ", 3)
        if len(parts) == 4 and parts[2] in "TtWwVvDdRrBb":
            start, size = int(parts[0], 16), int(parts[1], 16)
            rows.append((start, start + max(size, 1), parts[3]))
    rows.sort()
    return rows


def lookup(table, starts, address):
    index = bisect.bisect_right(starts, address) - 1
    while index >= 0 and table[index][0] == starts[index] and starts[index] <= address:
        start, end, name = table[index]
        if address < end:
            return start, name
        if start < address - 0x100000:
            break
        index -= 1
    return None


def collect(root):
    tags, legacy = [], []
    for folder in ("include", "src", "tests", "harness"):
        for path in sorted((root / folder).rglob("*")):
            if path.suffix not in (".hpp", ".cpp", ".h", ".inl"):
                continue
            rel = path.relative_to(root).as_posix()
            for line, content in enumerate(path.read_text().splitlines(), 1):
                if match := TAG.match(content):
                    found = ADDRESS.findall(match[1])
                    tags.append((rel, line, found, match[1].strip()))
                    if not found or not SEPARATORS.fullmatch(ADDRESS.sub("", match[1])):
                        legacy.append((rel, line, content.strip()))
                elif LEGACY.search(content):
                    legacy.append((rel, line, content.strip()))
    return tags, legacy


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--root", type=Path, default=ROOT)
    parser.add_argument("--executable", type=Path, default=EXECUTABLE)
    args = parser.parse_args()

    problems = []
    tags, legacy = collect(args.root)
    for rel, line, content in legacy:
        problems.append(f"{rel}:{line}: use `// Linux Civ6 VA 0x...` (addresses only) or `Civ6 VA 0x...`: {content}")

    rows = []
    if not args.executable.exists():
        problems.append(f"{args.executable}: missing pinned executable")
    elif (digest := sha256(args.executable)) != EXECUTABLE_SHA256:
        problems.append(f"{args.executable}: SHA-256 {digest} differs from pin")
    else:
        table = symbols(args.executable)
        starts = [row[0] for row in table]
        for rel, line, found, text in tags:
            for address in found:
                hit = lookup(table, starts, int(address, 16))
                if hit is None:
                    problems.append(f"{rel}:{line}: {address} is outside every defined Civ6 symbol")
                    continue
                start, name = hit
                offset = int(address, 16) - start
                rows.append({"va": address.lower(), "symbol": name,
                             "offset": hex(offset) if offset else "",
                             "location": f"{rel}:{line}"})

    out = args.root / OUT.relative_to(ROOT)
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, ["va", "symbol", "offset", "location"],
                                delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(sorted(rows, key=lambda r: (int(r["va"], 16), r["location"])))
    print(f"{len(rows)} tagged host addresses, {len({r['va'] for r in rows})} distinct; wrote {out.relative_to(args.root)}")
    for problem in problems:
        print(problem, file=sys.stderr)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
