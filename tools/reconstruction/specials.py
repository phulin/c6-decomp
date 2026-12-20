"""Inventory implicit XP2 special members emitted by Clang 6.

Run check.py first with --tree BASE/generated, then invoke this tool with
--base BASE [--probe]. The optional compile-only uses live in a separate
object and never enter libxp2.a. Read target/reconstruction/specials/specials.jsonl
for the original listings, linkage and emission status of each candidate.
references_match compares ordered direct calls and the multiset of vtables.
It does not verify instruction equivalence, arguments or runtime behavior.
"""
import argparse
from collections import Counter, defaultdict
import csv
import json
from pathlib import Path
import re
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from check import ROOT, quote, update
from port import Native, QUALIFIED, rows


def implemented(root):
    records = defaultdict(list)
    for path in sorted((root / "docs/functions").glob("*.tsv")):
        with path.open() as f:
            for r in csv.DictReader(f, delimiter="\t"):
                records[r["rva"]].append(r["status"])
    for f in (root / "native").rglob("*"):
        if f.suffix in {".cpp", ".hpp", ".inl"}:
            for a in re.findall(r"// Linux XP2 RVA (0x[0-9a-f]+)", f.read_text()):
                records.pop(a, None)
    with (root / "native/ports.tsv").open() as f:
        for r in csv.DictReader(f, delimiter="\t"):
            records.pop(r["rva"], None)
    return {a for a, states in records.items() if states == ["implemented"]}


def variant(owner, method, symbol):
    if not re.fullmatch(QUALIFIED, owner):
        return None
    parts = owner.split("::")
    prefix = "_ZN" + "".join(str(len(p)) + p for p in parts)
    if not symbol.startswith(prefix):
        return None
    tail = symbol[len(prefix):]
    if method == "~" + parts[-1] and re.fullmatch("D[012]Ev", tail):
        return tail[:2]
    if method == parts[-1] and re.fullmatch(r"C[12]E(v|RK?S\w*_|OS\w*_)", tail):
        return tail[:2]
    if method == "operator=" and re.fullmatch(r"aSE(RK?S\w*_|OS\w*_)", tail):
        return "aS"


def candidates(base, addresses, native):
    layouts = {r["owner"] for r in rows(base / "layout/layouts.jsonl") if r["status"] == "exact"}
    homes = {r["name"]: r["header"] for r in rows(base / "generated/coverage.jsonl") if r["header"]}
    for cls in rows(base / "types.jsonl"):
        owner = cls["name"]
        if owner not in homes:
            continue
        for m in cls["members"]:
            if m["kind"] != "method" or not m.get("artificial"):
                continue
            # The primary linkage can be D2 even at a D0 address.
            for d in m.get("definitions", []):
                if not d.get("rva") or not d.get("linkage"):
                    continue
                address, name = hex(d["rva"]), d["linkage"]
                if address not in addresses:
                    continue
                abi = variant(owner, m["name"], name)
                if not abi or not any(n == name and size > 0 for n, size in native.raw[address]):
                    continue
                code = native.body(address)
                if not code or "ud2" in code:
                    continue
                yield dict(rva=address, owner=owner, method=m["name"], linkage=name,
                           variant=abi, header=homes[owner], exact_layout=owner in layouts,
                           assembly=code)


def weak(path):
    text = subprocess.check_output(["nm", "-g", "--defined-only", path], text=True)
    return {parts[2] for line in text.splitlines()
            if len(parts := line.split()) == 3 and parts[1] == "W"}


def classify(entries, archive, probe):
    by_address = defaultdict(dict)
    for row in entries:
        by_address[row["rva"]][row["linkage"]] = row
    for _, group in sorted(by_address.items()):
        emitted = sorted(group.keys() & archive)
        observed = sorted(group.keys() & probe)
        selected = emitted or observed or sorted(group)
        row = group[selected[0]]
        yield dict(row, archive=emitted, probe=observed,
                   status="archive" if emitted else "probe" if observed else "absent")


PRELUDE = """#include "XP2.hpp"
#include <new>
#include <type_traits>

namespace SpecialMemberProbe {
template<class T, unsigned Mask>
void use(void* storage, T* p, T* q) {
    if constexpr ((Mask & 1) && std::is_default_constructible<T>::value)
        ::new (storage) T;
    if constexpr ((Mask & 2) && std::is_copy_constructible<T>::value)
        ::new (storage) T(*q);
    if constexpr ((Mask & 4) && std::is_move_constructible<T>::value)
        ::new (storage) T(static_cast<T&&>(*q));
    if constexpr ((Mask & 8) && std::is_copy_assignable<T>::value)
        *p = *q;
    if constexpr ((Mask & 16) && std::is_move_assignable<T>::value)
        *p = static_cast<T&&>(*q);
    if constexpr ((Mask & 32) && std::is_destructible<T>::value)
        p->T::~T();
}
"""


def probe_mask(abi, linkage):
    if abi.startswith("D"):
        return 32
    suffix = linkage.rsplit(abi + "E", 1)[1]
    if abi == "aS":
        return 16 if suffix.startswith("O") else 8
    return 1 if suffix == "v" else 4 if suffix.startswith("O") else 2


def compile_probe(out, build, owners):
    # Reuse the compiler, flags, depfiles and persistent Ninja log of check.py.
    src = out / "uses.cpp"
    obj = "reconstruction/specials.o"
    manifest = build / "specials.ninja"
    update(manifest, f"include reconstruction.ninja\nbuild {obj}: object {quote(src)}\n")
    lines = PRELUDE.splitlines()
    for owner in sorted(owners):
        lines.append(f"template void use<::{owner}, {owners[owner]}>(void*, ::{owner}*, ::{owner}*);")
    lines.append("}")
    update(src, "\n".join(lines) + "\n")
    subprocess.run(["ninja", "-C", build, "-f", manifest.name, "-j", "2", obj], check=True)
    return weak(build / obj)


def original_targets(image):
    """Keep the mangled names. Demangling loses D0 vs D1 vs D2."""
    plt = subprocess.check_output(["objdump", "-d", "-j", ".plt", image], text=True)
    calls = {int(addr, 16): sym for addr, sym in
             re.findall(r"^([0-9a-f]+) <(\w+)@plt>:", plt, re.M)}
    got = subprocess.check_output(["objdump", "-R", image], text=True)
    tables = {int(addr, 16): sym for addr, sym in
              re.findall(r"^([0-9a-f]+) R_X86_64_GLOB_DAT\s+(_ZTV\w+)$", got, re.M)}
    return calls, tables


def references(code, calls, tables):
    """Straight-line calls including terminal tail transfers, plus vtables."""
    targets, vtables = [], []
    for i, insn in enumerate(code):
        match = re.fullmatch(r"(call|jmp) ([0-9a-f]+) <.*@plt>", insn)
        if match:
            target = calls.get(int(match[2], 16))
            if not target or (match[1] == "jmp" and i != len(code) - 1):
                return None
            targets.append(target)
        elif "rip" in insn:
            ref = re.search(r"# ([0-9a-f]+) <", insn)
            if not ref or int(ref[1], 16) not in tables:
                return None
            vtables.append(tables[int(ref[1], 16)])
        elif insn.startswith(("call", "j", "loop")) or (insn == "ret" and i != len(code) - 1):
            return None
    if code[-1] != "ret" and not code[-1].startswith("jmp "):
        return None
    if targets or vtables:
        return tuple(targets), tuple(sorted(vtables))


def compiled_references(path):
    # Require agreement across all weak copies of an inline body.
    result = defaultdict(set)
    text = subprocess.check_output(["objdump", "-r", path], text=True)
    for name, block in re.findall(r"RELOCATION RECORDS FOR \[\.text\.(\w+)\]:\n(.*?)\n\n", text, re.S):
        calls, tables = [], []
        for line in block.splitlines()[1:]:
            _, kind, value = line.split()
            symbol = value.partition("-")[0]
            if kind == "R_X86_64_PLT32":
                calls.append(symbol)
            elif kind == "R_X86_64_GOTPCREL" and symbol.startswith("_ZTV"):
                tables.append(symbol)
            else:
                result[name].add(None)
                break
        else:
            result[name].add((tuple(calls), tuple(sorted(tables))))
    return result


def compare(row, originals, compiled):
    refs = references(row["assembly"], *originals)
    if refs is None or compiled.get(row["linkage"]) != {refs}:
        return False
    if row["variant"] == "D0":
        calls, _ = refs
        if len(calls) != 2 or not calls[0].endswith(("D1Ev", "D2Ev")) or calls[1] != "_ZdlPv":
            return False
    row.update(calls=refs[0], vtables=refs[1])
    return True


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--base", type=Path, default=ROOT / "target/reconstruction")
    p.add_argument("--probe", action="store_true")
    args = p.parse_args()
    build = ROOT / "target/cpp"
    out = ROOT / "target/reconstruction/specials"
    out.mkdir(parents=True, exist_ok=True)
    library = build / "reconstruction/libxp2.a"
    manifest = (build / "reconstruction.ninja").read_text()
    if "-I" + str(args.base.resolve() / "generated/include") + " " not in manifest:
        p.error("run check.py with --tree BASE/generated first")
    archive = weak(library)
    native = Native()
    entries = list(candidates(args.base, implemented(ROOT), native))
    owners = defaultdict(int)
    for r in entries:
        if r["exact_layout"]:
            owners[r["owner"]] |= probe_mask(r["variant"], r["linkage"])
    probe = compile_probe(out, build, owners) if args.probe else set()
    report = list(classify(entries, archive, probe))
    originals = original_targets(native.image)
    compiled = {"archive": compiled_references(library)}
    if args.probe:
        compiled["probe"] = compiled_references(build / "reconstruction/specials.o")
    for row in report:
        row["references_match"] = compare(row, originals, compiled.get(row["status"], {}))
    update(out / "specials.jsonl", "".join(json.dumps(r) + "\n" for r in report))
    for status in ("archive", "probe", "absent"):
        group = [r for r in report if r["status"] == status]
        matched = Counter(r["variant"] for r in group if r["exact_layout"] and r["references_match"])
        print(f"{status}: {len(group)} RVAs, {sum(matched.values())} with matching layout and references {dict(matched)}")


if __name__ == "__main__":
    main()
