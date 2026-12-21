"""Measure the XP2 GameEffects unity build separately from individual source files."""
from bisect import bisect_right
from collections import defaultdict
import csv
import json
import re
import subprocess

from check import update
from match import IMAGE, MODULE, ROOT, TREE, Image, Object, compare, compile_sources, identify, summarize

# DWARF places ArgumentProcessor and effect implementations in the same unit.
# Clang sees the definitions when selecting constructor and destructor variants.
UNIT = "_GameEffects_XP2_All.cpp"
OUT = ROOT / "target/reconstruction/match"


def ranges_for_unit(text):
    if not re.search(r'DW_AT_name\s+\("[^"]*/' + re.escape(UNIT) + r'"\)', text):
        raise ValueError("wrong XP2 compilation unit")
    listing = text.split("DW_TAG_subprogram", 1)[0]
    ranges = sorted((int(a, 16), int(b, 16)) for a, b in
                    re.findall(r"\[(0x[\da-f]+), (0x[\da-f]+)\)", listing))
    if not ranges or any(a >= b for a, b in ranges):
        raise ValueError("invalid XP2 unit ranges")
    return ranges


def contains(ranges, address):
    index = bisect_right(ranges, (address, 1 << 64)) - 1
    return index >= 0 and address < ranges[index][1]


def sources(ranges, rows):
    files = defaultdict(list)
    for row in rows:
        if row["output"].startswith("src/GameEffects/") and contains(ranges, int(row["rva"], 16)):
            files[row["output"]].append(row)
    # Complete types used to instantiate ArgumentProcessor's definition lookups.
    includes = [f"GameCore/Definition/{name}.hpp" for name in ("Civic", "Technology", "Route", "UnitOperation")]
    includes.extend(path[4:] for path in sorted(files, key=lambda f: min(int(r["rva"], 16) for r in files[f])))
    return files, "".join(f'#include "{path}"\n' for path in includes)


def main():
    image = Image(IMAGE, MODULE)
    info = subprocess.check_output(["llvm-dwarfdump-18", "--lookup=0x2343800", IMAGE], text=True)
    with (ROOT / "native/ports.tsv").open() as stream:
        files, text = sources(ranges_for_unit(info), csv.DictReader(stream, delimiter="\t"))
    if "src/GameEffects/ArgumentProcessor.cpp" not in files:
        raise ValueError("missing XP2 effect processor")
    OUT.mkdir(exist_ok=True, parents=True)
    source = OUT / "effects-unity.cpp"
    update(source, text)
    obj = Object(compile_sources([source], ["O1"], TREE, 1)["O1", source])
    results = []
    for path, rows in files.items():
        for row in rows:
            original, candidate = identify(image, obj, int(row["rva"], 16), row["linkage"])
            c = compare(image, original, obj, candidate)
            results.append(dict(rva=row["rva"], source="native/" + path, linkage=original.name,
                                original_size=len(c.original), candidate_size=len(c.candidate),
                                status=c.status, relocations=c.relocations, unresolved=c.unresolved))
    summary = summarize(results)
    report = dict(image_sha256=MODULE, unit=UNIT, files=len(files), profile="O1",
                  summary=summary, results=results)
    (OUT / "effects-unity.json").write_text(json.dumps(report, indent=2) + "\n")
    print(UNIT, len(files), "files", summary)
    return int(summary["matches"] != summary["total"])


if __name__ == "__main__":
    raise SystemExit(main())
