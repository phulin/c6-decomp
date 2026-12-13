"""Offline XP2 scalar accessor review. See docs/accessors.md."""
import argparse
import csv
import hashlib
import re
import subprocess
from collections import Counter, defaultdict
from pathlib import Path
from typing import NamedTuple

from inventory import IMAGE, MODULE, ROOT

GRAPH = ROOT / "target/graph"
OUT = ROOT / "target/accessors"
TOOLS = ROOT / "tools"
CPP = {"i32": "std::int32_t", "u32": "std::uint32_t", "bool": "bool"}
NATIVE = {"i32": "int", "u32": "unsigned int", "bool": "bool"}


class Access(NamedTuple):
    mode: str
    offset: int
    width: int


class Candidate(NamedTuple):
    owner: str
    member: str
    offset: int
    scalar: str
    mode: str
    method: str


def decode(body):
    # Entire x86-64 SysV function. Only [rdi + nonnegative displacement],
    # no SIB. Register bits must select eax (load) or esi/sil (store).
    for prefix, reg, mode, width in (
        (b"\x8b", 0, "get", 4), (b"\x89", 6, "set", 4),
        (b"\x8a", 0, "get", 1), (b"\x0f\xb6", 0, "get", 1), (b"\x40\x88", 6, "set", 1),
    ):
        if not body.startswith(prefix) or len(body) < len(prefix) + 2 or body[-1] != 0xc3:
            continue
        modrm = body[len(prefix)]
        disp = body[len(prefix) + 1:-1]
        if modrm & 63 != (reg << 3 | 7) or len(disp) != (0, 1, 4, -1)[modrm >> 6]:
            continue
        offset = int.from_bytes(disp, "little", signed=True)
        if offset >= 0:
            return Access(mode, offset, width)


def read(path):
    with path.open(newline="") as stream:
        yield from csv.DictReader(stream, delimiter="\t")


def witnesses():
    flags = subprocess.check_output(
        ["llvm-config-18", "--cxxflags", "--ldflags", "--libs", "--system-libs"], text=True)
    binary = OUT / "types"
    subprocess.run(["c++", TOOLS / "accessor_types.cpp", *flags.split(), "-O2", "-o", binary], check=True)
    path = OUT / "types.tsv"
    with path.open("w") as stream:
        subprocess.run([binary, IMAGE], stdout=stream, check=True)
    methods, fields = defaultdict(set), defaultdict(set)
    with path.open() as stream:
        for tag, *data in csv.reader(stream, delimiter="\t"):
            if tag == "method":
                start, *details = data
                methods[hex(int(start))].add(tuple(details))
            else:
                owner, offset, member, scalar = data
                fields[owner, int(offset)].add((member, scalar))
    return methods, fields


def verify(row, access, signatures, fields):
    if len(signatures) != 1:
        return
    size, owner, name, const, result, arg = next(iter(signatures))
    if size != row["bytes"] or name != row["symbol"]:
        return
    members = fields.get((owner, access.offset), ())
    if len(members) != 1:
        return
    member, scalar = next(iter(members))
    if member == "?" or scalar not in CPP or access.width != (1 if scalar == "bool" else 4):
        return
    if access.mode == "get":
        pattern = r"((?:Get|Is|Has)[A-Za-z0-9_]*)\(\) const"
        expected = ("1", scalar, "void")
    else:
        pattern = rf"(Set[A-Za-z0-9_]*)\({NATIVE[scalar]}\)"
        expected = ("0", "void", scalar)
    match = re.fullmatch(re.escape(owner + "::") + pattern, name)
    if match and expected == (const, result, arg):
        return Candidate(owner, member, access.offset, scalar, access.mode, match[1])


def scan(selected):
    with IMAGE.open("rb") as stream:
        if hashlib.file_digest(stream, "sha256").hexdigest() != MODULE:
            raise ValueError("XP2 image hash mismatch")
    symbols = {}
    for symbol in read(GRAPH / "symbols.tsv"):
        rva = symbol["rva"]
        symbols[rva] = None if rva in symbols else (symbol["size"], symbol["symbol"])
    coverage = {row["rva"]: (row["role"], row["walk"]) for row in read(GRAPH / "coverage.tsv")}
    outgoing = set()
    edges = defaultdict(list)
    for kind in ("direct", "indirect"):
        for row in read(GRAPH / f"{kind}.tsv"):
            source = row["source"]
            outgoing.add(source)
            if source in selected:
                edges[source].append(row)
    methods, fields = witnesses()
    candidates, scope, reasons = {}, {}, {}
    with IMAGE.open("rb") as image, (OUT / "candidates.tsv").open("w") as stream:
        table = csv.writer(stream, delimiter="\t", lineterminator="\n")
        table.writerow(["rva", "status", "group", "reach", "role", "walk", *Candidate._fields])
        counts = Counter()
        for row in read(GRAPH / "scope.tsv"):
            rva = row["rva"]
            if rva in selected:
                scope[rva] = row
            if row["group"] == "excluded" or row["reach"] == "outside":
                reasons[rva] = "excluded or outside graph walk"
            elif symbols.get(rva) != (row["bytes"], row["symbol"]):
                reasons[rva] = "ambiguous or missing symbol"
            elif rva in outgoing:
                reasons[rva] = "outgoing call or jump"
            elif int(row["bytes"]) > 8:
                reasons[rva] = "body too long"
            else:
                image.seek(int(rva, 16))  # XP2 executable LOAD has vaddr == file offset
                access = decode(image.read(int(row["bytes"])))
                if not access:
                    reasons[rva] = "unsupported instructions"
                    continue
                candidate = verify(row, access, methods.get(rva, ()), fields)
                if not candidate:
                    reasons[rva] = "no matching signature and direct scalar field"
                    continue
                candidates[rva] = candidate
                counts[row["status"], candidate.mode] += 1
                table.writerow([rva, row["status"], row["group"], row["reach"], *coverage.get(rva, ("", "")), *candidate])
    print("Typed candidates by current graph status and operation", dict(counts))
    return candidates, scope, reasons, edges


def mapping(path):
    result = {}
    owners, logical = {}, {}
    for row in read(path):
        owner = row["owner"]
        key = owner, row["member"], int(row["offset"]), row["scalar"]
        names = row["logical"], row["field"]
        if not all(re.fullmatch("[A-Za-z][A-Za-z0-9_]*", n) for n in names):
            raise ValueError(f"invalid logical name {names}")
        if (key in result or names in result.values() or owners.setdefault(owner, names[0]) != names[0]
                or logical.setdefault(names[0], owner) != owner):
            raise ValueError(f"ambiguous binding {key}")
        result[key] = names
    return result


def emit(entries):
    source = ["#include <cassert>", "#include <cstdint>", "#include <limits>", "",
              "namespace prototype {"]
    groups = defaultdict(list)
    for rva, candidate, (owner, field) in entries:
        groups[owner].append((rva, candidate, field))
    for owner, group in groups.items():
        source.append(f"struct {owner} {{")
        fields = {field: CPP[c.scalar] for _, c, field in group}
        for field, scalar in fields.items():
            source.append(f"    {scalar} {field}{{}};")
        for rva, c, field in group:
            scalar = CPP[c.scalar]
            source.append(f"    // Linux XP2 RVA {rva}")
            if c.mode == "get":
                source.append(f"    {scalar} {c.method}() const {{ return this->{field}; }}")
            else:
                source.append(f"    void {c.method}({scalar} input) {{ this->{field} = input; }}")
        source.append("};\n")
        for rva, c, field in group:
            source.extend([f"void test_{rva}() {{", f"    {owner} state;",
                           f"    using T = {CPP[c.scalar]};",
                           "    constexpr T cases[]{std::numeric_limits<T>::max(), T{},",
                           "                        std::numeric_limits<T>::lowest(), T{1}};",
                           "    for (T value : cases) {"])
            if c.mode == "get":
                source.extend([f"        state.{field} = value;",
                               f"        assert(state.{c.method}() == value);"])
            else:
                source.extend([f"        state.{c.method}(value);",
                               f"        assert(state.{field} == value);"])
            for other in fields:
                if other != field:
                    source.append(f"        assert(state.{other} == 0);")
            source.append("    }\n}\n")
    source.extend(["} // namespace prototype", "", "int main() {"])
    source.extend(f"    prototype::test_{rva}();" for rva, _, _ in entries)
    source.append("}\n")
    return "\n".join(source)


def generate(selected, bindings):
    candidates, scope, reasons, edges = scan(selected)
    entries, notes = [], []
    if selected - scope.keys():
        raise ValueError(f"unknown RVAs {selected - scope.keys()}")
    with (OUT / "partial.tsv").open("w") as stream:
        table = csv.writer(stream, delimiter="\t", lineterminator="\n")
        table.writerow(["rva", "implementation", "test", "status", "limits"])
        for rva, row in scope.items():
            candidate = candidates.get(rva)
            names = bindings.get(candidate[:4]) if candidate else None
            if names:
                entries.append((rva, candidate, names))
                table.writerow([rva, f"prototype::{names[0]}::{candidate.method}",
                                f"accessors.cpp test_{rva}", "partial", "Isolated prototype only"])
                continue
            reason = reasons.get(rva, "missing explicit field mapping")
            table.writerow([rva, "TODO", "TODO", "partial", reason])
            notes.extend([f"## {rva} `{row['symbol']}`", "",
                          f"Graph {row['group']} / {row['reach']} / {row['status']}. Rejected for {reason}.",
                          "", f"    // Linux XP2 RVA {rva}", "    // TODO verify signature and owner",
                          "", "Outgoing sites in address order (verify paths and dispatch)", ""])
            for edge in sorted(edges[rva], key=lambda e: int(e["site"], 16)):
                target = edge.get("target") or edge.get("external") or "unresolved " + edge["operand"]
                notes.append(f"- {edge['site']} {edge['kind']} `{target}`")
            notes.extend(["", "- [ ] Recover branches, writes, calls and RNG order.",
                          "- [ ] Test accepted and rejected inputs and compare state changes.", ""])
    (OUT / "review.md").write_text("\n".join(notes))
    path = OUT / "accessors.cpp"
    path.write_text(emit(entries))
    binary = OUT / "check"
    subprocess.run(["c++", "-std=c++20", "-Wall", "-Wextra", "-Werror", path, "-o", binary], check=True)
    subprocess.run([binary], check=True)
    print(f"Tested {len(entries)} generated definitions, scaffolded {len(selected) - len(entries)} in {OUT}")
    return {rva for rva, _, _ in entries}


DEMO = {
    "0x2b59780", "0x2b59790", "0x2d2af20", "0x2d2b2d0",  # Congress
    "0x2d073c0", "0x20a0e60", "0x22286c0", "0x1fccc60",  # grid, civic and building
    "0x2d03e40", "0x2d03e50", "0x206f810", "0x206f820",  # start region and deal
}
REJECT = "0x2a67120"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rvas", nargs="*", type=lambda s: hex(int(s, 16)))
    parser.add_argument("--fields", type=Path, default=TOOLS / "accessor_fields.tsv")
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    generated = generate(set(args.rvas) or DEMO | {REJECT}, mapping(args.fields))
    if not args.rvas and args.fields == TOOLS / "accessor_fields.tsv" and generated != DEMO:
        raise SystemExit("unexpected demonstration result")
