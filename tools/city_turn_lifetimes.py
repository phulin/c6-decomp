"""Check the emitted XP2 city and district subobject lifetimes and their callers."""
import json
import re

from class_assembly import read_tsv
from handler_assembly import check_plt, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES, trace
from special_members import Native

# Native nondeleting calls, including both FAutoVariable reset temporaries.
SITES = {
    "0x289ab40": ["0x289ab74"],
    "0x289af30": ["0x289af55"],
    "0x289b550": ["0x289b57a"],
    "0x289afe0": ["0x289b00a"],
    "0x28ae4e0": ["0x28ae501", "0x28ae510", "0x28ae518"],
    "0x28b6660": ["0x28b6675", "0x28b6684", "0x28b668e"],
    "0x2892010": ["0x2892daf", "0x2893649"],
    "0x2893ac0": ["0x2893be3"],
    "0x291d4b0": ["0x291db20", "0x291db47"],
    "0x291e300": ["0x291e33e"],
}


def verify(native):
    catalog = native.folder / "types.jsonl"
    require(digest(catalog) == TYPES, "unexpected DWARF catalog")
    classes = {}
    for line in catalog.open():
        if re.search(r'"name":"GameCore::(?:City::(?:Power|Combat|TurnManager)|District::Combat)","namespace"', line):
            row = json.loads(line)
            classes[row["name"]] = row

    records = list(read_tsv(ROOT / "docs/functions/city_turn_lifetimes.tsv"))
    records.extend(row for row in read_tsv(ROOT / "docs/functions/city_component_construction.tsv")
                   if row["rva"] == "0x28be590")
    targets = {}
    for record in records:
        owner, method = record["implementation"].rsplit("::", 1)
        row = classes[owner]
        address = record["rva"]
        [entry] = [m for m in row["members"] if m["name"] == method]
        require(not row["bases"] and not entry["virtual"] and entry["rvas"] == [int(address, 16)], address)
        if method == "operator=":
            names = [entry["linkage"]]
        else:
            variants = ["2"] if row["short_name"] == "Combat" else ["1", "2"]
            kind = "D" if method.startswith("~") else "C"
            names = [symbol(owner, kind + v) for v in variants]
            fields = [m for m in row["members"] if "offset" in m]
            if row["short_name"] == "TurnManager":
                require([(f["offset"], f["type"]) for f in fields] == [(0, "GameCore::City::Instance *")], owner)
                native.ordinary_pair(address, owner, method)
            elif kind == "D":
                cleanup = []
                for field in fields:
                    t = field["type"]
                    if t.startswith("GameCore::ParentPtr<"):
                        target = t + "::~ParentPtr()"
                    elif t.endswith("PowerSourceList"):
                        target = f"eastl::vector<{t[:-4]}, eastl::allocator>::~vector()"
                    else:
                        require(t in ("int", "bool", "GameCore::FixedPoint"), t)
                        continue
                    cleanup.append((field["offset"], target))
                require(trace(native, address, owner, {}) == (cleanup[::-1], []), address)
        require(sorted(s for s, _ in native.raw[address]) == names, address)
        targets[address] = names[0]

    edges = {row[1]: row for row in (line.split("\t") for line in
             (native.folder.parent / "graph/direct.tsv").open()) if row[0] in SITES}
    jumps = {}
    for caller, sites in SITES.items():
        offset, size = native.index[caller]
        listing = native.data[offset:offset + size].decode()
        for site in sites:
            origin, _, op, plt, callee = edges[site][:5]
            require(origin == caller and op == "call" and
                    re.search(fr"{site}: call\s+{plt[2:]} <", listing), site)
            jumps[int(plt, 16)] = targets[callee]
    require(set(jumps.values()) == set(targets.values()), "missing native caller")
    with native.image.open("rb") as image:
        check_plt(native, image, jumps)
    print(f"{len(targets)} emitted functions, {sum(map(len, SITES.values()))} caller sites verified")


if __name__ == "__main__":
    verify(Native())
