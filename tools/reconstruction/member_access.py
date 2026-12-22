"""Recover simple native members from DWARF and complete XP2 leaf bodies."""
import argparse
from collections import Counter, defaultdict
import csv
import json
from pathlib import Path
import re
import subprocess
import sys

from check import ROOT, update
from generate import Spellings
from migrate import publish
from port import IDENT, QUALIFIED, Native, rows
from progress import sites

BASE = ROOT / "target/reconstruction"


def fields(item, tracked):
    for f in item["members"]:
        if f["kind"] != "field" or f.get("static") or "offset" not in f or "bit_size" in f:
            continue
        if not re.fullmatch(IDENT, f["name"]) or f.get("artificial"):
            continue
        yield f["offset"], f["name"], f["type"], False
        value = tracked.get(f["type"])
        if value:
            yield f["offset"] + value["offset"], f["name"] + ".get()", value["type"], True


def storage(t, enums):
    if t == "bool":
        return "BYTE", "al", "sil"
    if t.endswith(" *") or t in {"uint64", "int64", "unsigned long", "long", "size_t"}:
        return "QWORD", "rax", "rsi"
    if t in {"uint", "uint32", "int32", "int", "unsigned int"} or enums.get(t) == 4:
        return "DWORD", "eax", "esi"


def recover(method, code, members, enums):
    """Require a unique typed member for the exact memory access."""
    result = method["type"]
    args = method["params"]
    if code == ("ret",) and result == "void":
        return ""
    if code == ("xor eax,eax", "ret"):
        if result == "bool":
            return "return false;"
        if result.endswith(" *"):
            return "return nullptr;"
        if result in {"int", "uint", "unsigned int", "uint32"}:
            return "return 0;"
    if result == "bool" and code == ("mov al,0x1", "ret"):
        return "return true;"
    if method["static"] or len(args) > 1 or len(code) != 2 or code[1] != "ret":
        return None
    hits = []
    for offset, field, kind, tracked in members:
        loc = "[rdi" + (f"+{offset:#x}" if offset else "") + "]"
        if not args and code[0] == (f"lea rax,{loc}" if offset else "mov rax,rdi"):
            const = "const " if method["const"] or tracked else ""
            if result == const + kind + " &":
                hits.append(f"return {field};")
            if result == const + kind + " *" and not tracked:
                hits.append(f"return &{field};")
        registers = storage(kind, enums)
        if not registers:
            continue
        size, dest, source = registers
        obj = f"{size} PTR {loc}"
        # Top-level const on a scalar return leaves the load unchanged.
        # A leading const on a pointer type would qualify the pointee.
        same_value = result == kind or (not kind.endswith(" *") and result == "const " + kind)
        if not args and same_value and code[0] == f"mov {dest},{obj}":
            hits.append(f"return {field};")
        if result != "void" or tracked or method["const"]:
            continue
        if args and args[0]["type"] == kind:
            if code[0] == f"mov {obj},{source}":
                hits.append(f"this->{field} = value;")
            if kind in {"int", "unsigned int", "uint", "uint32"} and code[0] == f"add {obj},{source}":
                hits.append(f"this->{field} += value;")
        if not args and kind == "bool":
            for value in (0, 1):
                if code[0] == f"mov {obj},0x{value}":
                    hits.append(f"{field} = {'true' if value else 'false'};")
    return hits[0] if len(hits) == 1 else None


def candidates(base, native, owners):
    tree = base / "generated"
    spell = Spellings(list(rows(base / "aliases.jsonl")))
    homes = {r["name"]: r["header"] for r in rows(tree / "coverage.jsonl") if r["header"]}
    enums = {r["name"]: r["size"] for r in rows(base / "enums.jsonl") if "size" in r}
    tracked = {}
    for item in rows(base / "types.jsonl"):
        if item["name"].startswith("FAutoVariable<"):
            for f in item["members"]:
                if f["kind"] == "field" and f["name"] == "m_value" and "offset" in f:
                    tracked[item["name"]] = f
    direct, shared, _ = sites(ROOT)
    remaining = set()
    for path in (ROOT / "docs/functions").glob("*.tsv"):
        with path.open() as f:
            remaining.update(r["rva"] for r in csv.DictReader(f, delimiter="\t")
                             if r["status"] == "implemented")
    remaining.difference_update(direct, shared)
    classes = {r["owner"]: list(fields(r["native"], tracked)) for r in rows(base / "audit/classes.jsonl")
               if r["native"] and owners.match(r["owner"])}
    bodies = {}
    seen = Counter()
    for row in rows(base / "audit/methods.jsonl"):
        rva, owner, m = row["rva"], row["owner"], row["native"]
        if rva not in remaining:
            continue
        seen[rva] += 1
        if owner not in classes or owner not in homes or not re.fullmatch(QUALIFIED, owner):
            continue
        if m.get("artificial") or not m["type"] or m["volatile"] or not re.fullmatch(IDENT, m["name"]):
            continue
        if rva not in native.index or m["linkage"] not in {n for n, size in native.raw[rva] if size}:
            continue
        code = native.body(rva)
        if len(code) > 2 or any(re.search(r"[\[(]", p["type"]) for p in m["params"]):
            continue
        statement = recover(m, code, classes[owner], enums)
        if statement is None:
            continue
        header = homes[owner]
        if f"// XP2 declaration {rva}\n" not in (tree / "include" / header).read_text():
            continue
        args = ", ".join(spell(p["type"]) + (" value" if "value;" in statement else "")
                         for p in m["params"])
        suffix = " const" if m["const"] else ""
        result = spell(m["type"])
        body = f'{result} {owner}::{m["name"]}({args}){suffix} {{'
        if statement:
            body += " " + statement + " "
        body += "}"
        bodies[rva] = dict(rva=rva, owner=owner, method=m["name"], linkage=m["linkage"],
                           header=header, output="src/" + header[:-4] + ".cpp", body=body,
                           evidence="accessor", status="staged")
    return [item for addr, item in bodies.items() if seen[addr] == 1]


def stage(out, items):
    groups = defaultdict(list)
    for item in items:
        groups[item["output"]].append(item)
    for file, group in groups.items():
        lines = [f'#include "{group[0]["header"]}"']
        if any(".get()" in r["body"] for r in group):
            lines.append('#include "FAutoVariableAccess.inl"')
        for item in group:
            lines.extend(["", "// Linux XP2 RVA " + item["rva"], item["body"]])
        dest = out / file
        dest.parent.mkdir(parents=True, exist_ok=True)
        update(dest, "\n".join(lines) + "\n")
    update(out / "ports.jsonl", "".join(json.dumps(r) + "\n" for r in items))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--owners", default=".*")
    parser.add_argument("-j", type=int, default=3)
    parser.add_argument("--install", action="store_true")
    args = parser.parse_args()
    out = BASE / "accessors"
    out.mkdir(exist_ok=True)
    items = candidates(BASE, Native(), re.compile(args.owners))
    stage(out, items)
    print(f"Recovered {len(items)} additional leaf methods", flush=True)
    if not items:
        return
    subprocess.run([sys.executable, "-B", Path(__file__).with_name("check.py"),
                    "--ports", out, "-j", str(args.j)], cwd=ROOT, check=True)
    if args.install:
        publish(out, ROOT / "native")


if __name__ == "__main__":
    main()
