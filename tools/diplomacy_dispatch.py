"""Compare the emitted primary vtables of the diplomacy family with Linux XP2."""
from collections import defaultdict
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from classification import validate
from handler_assembly import SLOTS
from inventory import ROOT, digest, require
from special_members import eastl_flags, objdump
from xp2 import evidence

PREFIX = "GameEffects::Effects::Diplomacy"


def signature(name):
    # The host uses libstdc++ and the pinned image uses libc++.
    return name.replace("std::__1::", "std::").replace("std::__cxx11::", "std::")


def check():
    graph = evidence().parent / "graph"
    validate(graph / "symbols.tsv")
    require(digest(graph / "slots.tsv") == SLOTS, "unexpected XP2 slots")
    slots = defaultdict(dict)
    for row in read_tsv(graph / "slots.tsv"):
        owner = row["owner"]
        if owner.startswith(PREFIX):
            require(row["subobject"] == "0" and row["rtti"] == owner, owner)
            slots[owner][int(row["slot"], 16)] = row["target"] or row["external"]
    symbols = {r["rva"]: signature(r["symbol"]) for r in read_tsv(graph / "symbols.tsv")
               if r["symbol"].startswith(PREFIX)}
    symbols["__cxa_pure_virtual"] = "__cxa_pure_virtual"
    sources = sorted((ROOT / "src/GameEffects/Effects").glob("Diplomacy*.cpp"))
    with TemporaryDirectory() as folder:
        path = Path(folder) / "effects.o"
        subprocess.run(["clang++-18", "-std=c++20", "-O1", "-fPIC", "-fdata-sections",
                        "-Wno-inconsistent-missing-override", *eastl_flags(), "-I", ROOT / "include",
                        "-x", "c++", "-c", "-o", path, "-"], check=True, text=True,
                       input="".join(f'#include "{src}"\n' for src in sources))
        relocations = objdump(path, "-Cr")
    count = 0
    for table in relocations.split("RELOCATION RECORDS FOR "):
        if not table.startswith("[.data.rel.ro._ZTVN11GameEffects7Effects"):
            continue
        entries = {int(off, 16) - 16: signature(name) for off, name in
                   re.findall(r"^([0-9a-f]+) R_X86_64_64 +(.+)$", table, re.M)}
        owner = entries.pop(-8).removeprefix("typeinfo for ")
        if not owner.startswith(PREFIX):
            continue
        native = slots.pop(owner)
        require(entries.keys() == native.keys(), owner)
        for offset, target in native.items():
            if offset in (0x58, 0x60):
                # Implicit destructor aliases are verified in effect_lifetimes.
                require("::~" in entries[offset] and "::~" in symbols[target], owner)
            else:
                require(entries[offset] == symbols[target],
                        f"{owner} {offset:#x}: {entries[offset]} differs from {symbols[target]}")
        count += 1
    require(not slots and count == 57, f"unexpected diplomacy inventory {count}, {list(slots)}")
    print(f"Verified {count} diplomacy vtables including typed overloads and initializer hooks")


if __name__ == "__main__":
    check()
