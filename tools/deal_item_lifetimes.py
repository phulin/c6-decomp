#!/usr/bin/env python3
"""Verify XP2 deal-item ABI destructors and payload ownership against DWARF."""
import csv
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REFERENCE = Path("/home/phulin/c6-decomp")
sys.path.insert(0, str(REFERENCE / "tools"))
from special_members import Native  # noqa: E402

PREFIX = "GameCore::Diplomacy::Deal::Item::"
DTORS = {
    "Instance": {0x2c71d80: {"D1", "D2"}, 0x2c71da0: {"D0"}},
    "Agreements": {0x2c6b0c0: {"D1", "D2"}, 0x2c6b260: {"D0"}},
    "Captive": {0x2c6dc50: {"D1", "D2"}, 0x2c6dc60: {"D0"}},
    "Cities": {0x2c6e5c0: {"D1", "D2"}, 0x2c6e5d0: {"D0"}},
    "Favor": {0x2c70450: {"D0"}},
    "Gold": {0x2c70ec0: {"D0"}},
    "GreatWork": {0x2c71110: {"D1", "D2"}, 0x2c71120: {"D0"}},
    "Resources": {0x2c72c40: {"D1", "D2"}, 0x2c72d70: {"D0"}},
}
SLOTS = {
    "Instance": ("0x2c71d80", "0x2c71da0"),
    "Agreements": ("0x2c6b0c0", "0x2c6b260"),
    "Captive": ("0x2c6dc50", "0x2c6dc60"),
    "Cities": ("0x2c6e5c0", "0x2c6e5d0"),
    "Favor": ("0x2c71d80", "0x2c70450"),
    "Gold": ("0x2c71d80", "0x2c70ec0"),
    "GreatWork": ("0x2c71110", "0x2c71120"),
    "Resources": ("0x2c72c40", "0x2c72d70"),
}


def require(condition, message):
    if not condition:
        raise AssertionError(message)


def source_class(text, name):
    match = re.search(r"\bstruct\s+" + re.escape(name) + r"\b[^;{]*\{", text)
    require(match, f"missing struct {name}")
    start = match.end()
    depth = 1
    for end in range(start, len(text)):
        depth += (text[end] == "{") - (text[end] == "}")
        if not depth:
            return text[start:end]
    raise AssertionError(f"unterminated struct {name}")


def main():
    native = Native()
    types = {}
    for line in (native.folder / "types.jsonl").read_text().splitlines():
        item = json.loads(line)
        if item.get("name", "").startswith(PREFIX):
            types[item["short_name"]] = item
    require(set(types) >= set(DTORS), "missing deal-item DWARF types")

    for name, addresses in DTORS.items():
        owner = PREFIX + name
        layout = types[name]
        destructor = next((m for m in layout["members"] if m.get("name") == "~" + name), None)
        require(destructor is not None, f"{name}: missing destructor DIE")
        actual_rvas = {hex(int(value)) for value in destructor.get("rvas", [])}
        expected_rvas = {hex(value) for value in addresses}
        require(actual_rvas == expected_rvas, f"{name}: unexpected destructor RVAs {actual_rvas}")
        for address, variants in addresses.items():
            raw = native.raw[hex(address)]
            actual = {f"D{m.group(1)}" for symbol, _ in raw
                      if (m := re.search(r"D([012])Ev$", symbol))}
            require(actual == variants and all(size > 0 for _, size in raw),
                    f"{address:#x}: ABI variants {actual}, expected {variants}")
            body = native.body(hex(address))
            if address == 0x2c71da0:
                require(body == ("ud2",), "abstract base deleting dtor must remain unreachable")
            elif "D0" in variants:
                require(any("operator delete(void*)" in op for op in body),
                        f"{address:#x}: deleting dtor does not free storage")
                parent = types[name]["bases"]
                base = parent[0]["name"] if parent else None
                complete = any("D1" in pair for pair in addresses.values())
                target = f"{owner}::~{name}" if complete else f"{base}::~"
                require(any(target in op for op in body),
                        f"{address:#x}: no {target} complete dtor call")

    with (REFERENCE / "target/graph/slots.tsv").open(newline="") as stream:
        slots = list(csv.DictReader(stream, delimiter="\t"))
    for name, expected in SLOTS.items():
        owner = PREFIX + name
        found = {row["slot"]: row["target"] for row in slots
                 if row["owner"] == owner and row["slot"] in ("0x0", "0x8")}
        require((found.get("0x0"), found.get("0x8")) == expected,
                f"{name}: unexpected primary dtor slots {found}")

    for name in ("Favor", "Gold", "Resources"):
        fields = [m for m in types[name]["members"]
                  if m.get("kind") == "field" and m.get("name") == "m_iAmount"]
        require(len(fields) == 1 and fields[0]["type"] == "int" and fields[0]["offset"] == 140,
                f"{name}: unexpected amount payload {fields}")
    held = [m for m in types["GreatWork"]["members"]
            if m.get("kind") == "field" and m.get("name") == "m_iHeldGreatWork"]
    require(len(held) == 1 and held[0]["type"] == "GameCore::GreatWorkListIndex"
            and held[0]["offset"] == 140, f"GreatWork: unexpected held-work payload {held}")
    for name in ("Instance", "Agreements", "Captive", "Cities"):
        fields = [m for m in types[name]["members"] if m.get("kind") == "field"]
        require(not any(m.get("name") in ("m_iAmount", "m_iHeldGreatWork") for m in fields),
                f"{name}: unexpectedly owns a derived payload")

    for address, required in {
        0x2c6b0c0: ("Agreements::Revoke()", "Instance::~Instance()"),
        0x2c72c40: ("Resources::Revoke()", "Instance::~Instance()"),
        0x2c71d80: ("TypedVariantMap::~TypedVariantMap()",),
    }.items():
        body = native.body(hex(address))
        for fragment in required:
            require(any(fragment in op for op in body), f"{address:#x}: missing {fragment}")

    header = (ROOT / "include/GameCore/Diplomacy/Deal/Instance.hpp").read_text()
    terms = (ROOT / "include/GameCore/Diplomacy/Deal/Item/Terms.hpp").read_text()
    agreements = (ROOT / "include/GameCore/Diplomacy/Deal/Item/Agreements.hpp").read_text()
    base = source_class(header, "Instance")
    require(re.search(r"\bfrom\s*,\s*to\s*,\s*duration\s*;", base)
            and not re.search(r"\bamount\b", base), "base item source still owns amount")
    for name, text in (("Gold", header), ("Resources", header), ("Favor", terms)):
        body = source_class(text, name)
        require(re.search(r"Simulation::Deals::Int\s+amount\s*=\s*0\s*;", body),
                f"{name}: no concrete amount member")
    great_work = source_class(terms, "GreatWork")
    require("GameCore::GreatWorkListIndex held_work" in great_work and "retry" not in great_work,
            "GreatWork does not retain native held-work state")
    require("virtual Simulation::Deals::Int GetAmount() const" in base
            and "Simulation::Deals::Int GetAmount() const override" in source_class(header, "Gold")
            and "Simulation::Deals::Int GetAmount() const override" in source_class(header, "Resources")
            and "Simulation::Deals::Int GetAmount() const override" in source_class(terms, "Favor"),
            "amount accessors do not preserve virtual dispatch")
    source = "\n".join(path.read_text() for path in (
        ROOT / "include/GameCore/Diplomacy/Deal/Instance.hpp",
        ROOT / "include/GameCore/Diplomacy/Deal/Item/Terms.hpp",
        ROOT / "include/GameCore/Diplomacy/Deal/Item/Agreements.hpp",
        ROOT / "src/GameCore/Diplomacy/Deal/Instance.cpp",
        ROOT / "src/GameCore/Diplomacy/Deal/Item/Terms.cpp",
        ROOT / "src/GameCore/Diplomacy/Deal/Item/Agreements.cpp",
    ))
    require(not re.search(r"\bvoid\s+(?:Instance|Agreements|Captive|Cities|Favor|Gold|GreatWork|Resources)::Destruct\s*\(", source),
            "fake ABI Destruct wrapper remains in the deal-item family")
    require("Instance(context, from, to, duration, amount)" not in source
            and "Resources::Resources(Simulation::Deals::Context& context, Simulation::Deals::Int from" not in source
            and "Agreements::Agreements(Simulation::Deals::Context& context, Simulation::Deals::Int from" not in source,
            "artificial value-taking constructor remains")
    print("Verified deal-item destructor ABI/vtables, Revoke paths and DWARF payload ownership")


if __name__ == "__main__":
    main()
