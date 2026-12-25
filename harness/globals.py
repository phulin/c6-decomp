#!/usr/bin/env python3
"""Compare the starting values of global variables with the original library.

Matching covers code only, so a variable that starts with the wrong value goes
unseen there. Run it after harness/link.py. Constants and pointers are read from
the files; a variable that start-up code fills in cannot be compared this way.
"""
import argparse
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]

# The C++ sets these before main. The original's compiler stored the results.
SET_AT_STARTUP = {"GameCore::AI::ValueManager::INVALID_PV", "GameCore::Lua::ms_kObserverReference", "GameCore::City::ms_empty"}
SPECIAL = ("_ZTV", "_ZTI", "_ZTS", "_ZTT", "_ZGV")


def readelf(option, path):
    return subprocess.run(["readelf", option, str(path)], text=True, capture_output=True, check=True).stdout.splitlines()


def variables(path):
    """Map each variable's name to its bytes, or None if they hold an address. Leaves out reused names."""
    sections = {}
    for line in readelf("-SW", path):
        if found := re.match(r"\s*\[\s*(\d+)\]\s+\S*\s+(\S+)\s+([0-9a-f]{16})\s+([0-9a-f]+)", line):
            sections[found[1]] = found[2], int(found[3], 16), int(found[4], 16)
    addresses = {int(line.split()[0], 16) for line in readelf("-rW", path) if re.match(r"[0-9a-f]{16}\s", line)}
    data = path.read_bytes()
    places = {}
    for line in readelf("-sW", path):
        fields = line.split()
        if len(fields) == 8 and fields[3] == "OBJECT" and fields[6] in sections and int(fields[2], 0):
            places.setdefault(fields[7], set()).add((int(fields[1], 16), int(fields[2], 0), fields[6]))
    result = {}
    for name, found in places.items():
        if len(found) > 1 or not name.startswith("_Z") or name.startswith(SPECIAL):
            continue
        (address, size, section), = found
        kind, start, offset = sections[section]
        if any(at in addresses for at in range(address, address + size)):
            result[name] = None
        elif kind == "NOBITS":
            result[name] = bytes(size)
        else:
            result[name] = data[offset + address - start:][:size]
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("original", type=Path, help="the original libGameCore_XP2.so")
    parser.add_argument("--program", type=Path, default=ROOT / "target/cpp/harness/c6")
    args = parser.parse_args()
    original, ours = variables(args.original), variables(args.program)
    shared = sorted(original.keys() & ours.keys())
    different = [name for name in shared if original[name] != ours[name]]
    plain = subprocess.run(["c++filt"], input="\n".join(different), text=True, capture_output=True, check=True).stdout.splitlines()
    show = lambda value: "an address" if value is None else f"{len(value)} bytes {value[:16].hex()}"
    lines = [f"{label}: {show(original[name])}, ours {show(ours[name])}"
             for name, label in zip(different, plain) if label not in SET_AT_STARTUP]
    print("\n".join([*lines, f"{len(shared)} variables compared, {len(lines)} differ"]))
    raise SystemExit(bool(lines))


if __name__ == "__main__":
    main()
