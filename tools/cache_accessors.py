"""Check Cache state accessors against XP2 DWARF and both compiled bodies."""
import json
import re
import subprocess
import tempfile
from pathlib import Path

from accessors import Access, decode, read
from definition_accessors import flags
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, eastl_flags

ENUMS = "2418975c5e27b4a332eb2544023292c83cb21c251f895a58c514582680b11ab2"
RECORDS = ROOT / "docs/functions/cache_accessors.tsv"
SCALARS = {"int": "int", "uint": "unsigned int", "uint32": "unsigned int", "bool": "bool"}


def load(native):
    types, enums = native.folder / "types.jsonl", native.folder / "enums.jsonl"
    require(digest(types) == TYPES and digest(enums) == ENUMS, "wrong XP2 DWARF")
    with enums.open() as source:
        signed = {e["name"] for e in map(json.loads, source)
                  if e["size"] == 4 and " : int {" in e["decl"]}
    with types.open() as source:
        classes = {c["name"]: c for line in source if 'GameCore::' in line and
                   (c := json.loads(line))["name"].startswith("GameCore::")}
    return classes, signed


def paths(classes, owner, prefix=(), base=0):
    for field in classes[owner]["members"]:
        if field["kind"] != "field" or field["static"]:
            continue
        offset = base + field["offset"]
        path = (*prefix, field)
        yield path, offset
        kind = field["type"]
        if kind in classes and (kind == owner + "::Values" or "::Reflection::" in kind):
            yield from paths(classes, kind, path, offset)


def match(method, field, offset, signed, body, raw):
    kind, result = field["type"], method["type"].removeprefix("const ")
    mem = f"[rdi+{offset:#x}]" if offset else "[rdi]"
    if result == kind + " &":
        if body == (f"lea rax,{mem}; ret" if offset else "mov rax,rdi; ret"):
            return "reference"
        if offset == 128 and body == "sub rdi,0xffffffffffffff80; mov rax,rdi; ret":
            return "reference"
    if kind.endswith(" *") and body == f"mov rax,QWORD PTR {mem}; ret":
        if result == kind:
            return "pointer"
        if result == kind[:-1] + "&":
            return "dereference"
    if kind not in signed and kind not in SCALARS:
        return
    if SCALARS.get(kind, kind) != SCALARS.get(result, result):
        if kind not in signed or result != "int":
            return
    if field.get("bit_size"):
        if kind != "bool":
            return
        bit = 7 - field["bit_offset"]
        if (flags(dict(field, offset=offset), body, False)
                or bit == 7 and body == f"mov al,BYTE PTR {mem}; shr al,0x7; ret"
                or bit == 0 and body == f"movzx eax,WORD PTR {mem}; and eax,0x1; ret"):
            return "flag"
    elif decode(raw) == Access("get", offset, 1 if kind == "bool" else 4):
        return "scalar"


def verify(native, selected, classes, signed):
    with native.image.open("rb") as image:
        for owner, cls in classes.items():
            if not owner.startswith("GameCore::Cache::"):
                continue
            for m in cls["members"]:
                if (m["kind"] != "method" or m["params"] or m["static"]
                        or m["volatile"]):
                    continue
                for addr in m.get("rvas", []):
                    rva = hex(addr)
                    if rva not in selected or not m["name"].startswith(("Get", "Edit", "Can", "Has", "Is", "Ignores", "Calc")):
                        continue
                    if len(native.raw[rva]) != 1:
                        continue
                    symbol, size = native.raw[rva][0]
                    require(symbol == m["linkage"], f"{rva}: wrong linkage")
                    image.seek(addr)
                    raw = image.read(size)
                    body = "; ".join(native.body(rva))
                    matches = []
                    for path, offset in paths(classes, owner):
                        mode = match(m, path[-1], offset, signed, body, raw)
                        if mode:
                            matches.append((path, offset, mode))
                    if len(matches) == 1:
                        yield rva, owner, m, *matches[0]


def probe(rva, owner, method, path, offset, mode):
    result = SCALARS.get(method["type"], method["type"])
    const = " const" if method["const"] else ""
    name = method["name"]
    lines = [f"using Method_{rva} = {result} ({owner}::*)(){const};",
             f"static_assert(std::is_same_v<decltype(static_cast<Method_{rva}>(&{owner}::{name})), Method_{rva}>);"]
    expr = "obj"
    for field in path:
        expr += "." + field["name"]
        kind = SCALARS.get(field["type"], field["type"])
        lines.append(f"static_assert(std::is_same_v<decltype(std::declval<{owner}&>(){expr[3:]}), {kind}>);")
    if mode == "dereference":
        expr = "*" + expr
    if mode == "scalar" and kind not in SCALARS.values():
        lines.append(f"static_assert(std::is_same_v<std::underlying_type_t<{kind}>, int>);")
    lines.append(f'extern "C" {result} field_{rva}({owner}{const}& obj) {{ return {expr}; }}')
    return "\n".join(lines)


def compiled(entries):
    modules = {r["rva"]: r["module"] for r in read(ROOT / "docs/scaffold_inventory.tsv")}
    files = sorted({modules[rva] for rva, *_ in entries})
    files.extend(f"GameCore/{name}/Reflection/Variants1" for name in ("CityGrowth", "CityCulture", "UnitRockBand"))
    lines = [f'#include "{path}.cpp"' for path in files]
    lines.extend(probe(*entry) for entry in entries)
    with tempfile.TemporaryDirectory(dir=ROOT / "target") as tmp:
        obj = Path(tmp) / "cache.o"
        # Only the generated test probes need access to private cache state.
        subprocess.run(["clang++-18", "-std=c++20", "-O2", "-fno-access-control",
                        "-Wno-return-type-c-linkage", *eastl_flags(), "-I", ROOT / "include",
                        "-I", ROOT / "src", "-x", "c++", "-c", "-", "-o", obj],
                       input="\n".join(lines), text=True, check=True)
        asm = subprocess.check_output(["objdump", "-dr", "-Mintel", "--no-show-raw-insn", obj], text=True)
    bodies = {}
    for name, block in re.findall(r"^[0-9a-f]+ <([^>]+)>:\n((?:[^\n]+\n)+)", asm, re.M):
        ops = [" ".join(line.split(":", 1)[1].split()) for line in block.splitlines() if "nop" not in line]
        bodies[name] = "; ".join(ops).removesuffix("; xchg ax,ax")
    return bodies


def constructors(native, classes, bodies):
    """Check both C1/C2 aliases, nested constructor calls and resulting stores."""
    records = {row["implementation"]: row["rva"] for row in read(RECORDS.with_name("cache_construction.tsv"))}

    def check(owner, original, stores, parent=False):
        name = owner.split("::")[-1]
        rva = records.pop(owner + "::" + name)
        ctor, = [m for m in classes[owner]["members"] if m["kind"] == "method" and m["name"] == name]
        require(ctor["rvas"] == [int(rva, 16)], rva)
        linkage = ctor["linkage"]
        aliases = {linkage, linkage.replace("C2E", "C1E")} if parent else {linkage}
        require({sym for sym, _ in native.raw[rva]} == aliases, rva)
        actual = re.sub(r"(call|jmp) [0-9a-f]+ <", r"\1 <", "; ".join(native.body(rva)))
        require(actual == original, f"{rva}: {actual}")
        # Clang can label the same address with either constructor spelling.
        emitted = [bodies[key] for key in (linkage, linkage.replace("C2E", "C1E")) if key in bodies]
        require(emitted and all(body == stores for body in emitted), f"{rva}: {emitted}")

    require(native.body("0x1fceb60") == ("mov DWORD PTR [rdi],0x0", "ret"), "Q8 default")
    for group, name in (("City", "Growth"), ("City", "Culture"), ("Unit", "RockBand")):
        outer = f"GameCore::Cache::{group}::{name}"
        inner = f"GameCore::{group}{name}::Reflection::Variants1"
        store = "mov QWORD PTR [rdi],rsi; "
        if name == "RockBand":
            direct = "mov QWORD PTR [rdi],0x1; mov WORD PTR [rdi+0x8],0x0; ret"
            nested = "mov QWORD PTR [rdi+0x8],0x1; mov WORD PTR [rdi+0x10],0x0; ret"
            check(inner, direct, direct)
            target = inner + "::Variants1"
        else:
            fields = [f["offset"] for f in classes[inner]["members"]
                      if f["kind"] == "field" and f["type"] == "GameCore::FixedPoint"]
            q8 = "<FixedPointT<8u>::FixedPointT()@plt>"
            calls = "push rbx; mov rbx,rdi; "
            calls += "".join(f"lea rdi,[rbx+{d:#x}]; call {q8}; " for d in fields[:-1])
            calls += f"add rbx,{fields[-1]:#x}; mov rdi,rbx; pop rbx; jmp {q8}"

            def zero(base):
                # The two overlapping SIMD writes clear seven consecutive Q8s.
                ops = f"mov QWORD PTR [rdi+{base + fields[-2]:#x}],0x0; "
                require(fields[-1] == fields[-2] + 4, name)
                if len(fields) > 2:
                    require(fields[:-2] == list(range(8, 36, 4)), name)
                    ops += (f"xorps xmm0,xmm0; movups XMMWORD PTR [rdi+{base + 8:#x}],xmm0; "
                            f"movups XMMWORD PTR [rdi+{base + 20:#x}],xmm0; ")
                return ops + "ret"

            check(inner, calls, zero(0))
            check(outer + "::Values", f"jmp <{inner}::Variants1()@plt>", zero(0))
            nested = zero(8)
            target = outer + "::Values::Values"
        check(outer, store + f"add rdi,0x8; jmp <{target}()@plt>", store + nested, parent=True)
    require(not records, f"unverified constructors {records}")


def review():
    records = {row["rva"]: row for row in read(RECORDS)}
    native = Native()
    classes, signed = load(native)
    entries = list(verify(native, records, classes, signed))
    require(len(entries) == len(records) == 251, "incomplete Cache coverage")
    bodies = compiled(entries)
    for rva, owner, m, path, offset, mode in entries:
        row = records.pop(rva)
        require(row["implementation"] == owner + "::" + m["name"], rva)
        detail = ".".join(field["name"] for field in path) + f" at XP2 {offset:#x}"
        if mode == "flag":
            detail += f' bit {7 - path[-1]["bit_offset"]}'
        require(row["limits"].startswith(detail + ","), rva)
        actual = bodies[m["linkage"]]
        expected = bodies["field_" + rva]
        require(expected.endswith("; ret") and actual == expected, f"{rva}: {actual} != {expected}")
    require(not records, f"unverified Cache accessors {list(records)}")
    constructors(native, classes, bodies)
    print(f"{len(entries)} native and compiled Cache accessors and 8 constructors verified")


if __name__ == "__main__":
    review()
