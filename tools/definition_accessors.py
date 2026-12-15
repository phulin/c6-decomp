"""Verify typed XP2 definition accessors against the complete native functions."""
import json
import subprocess
import tempfile
from pathlib import Path
import re

from accessors import Access, decode, read
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, eastl_flags

NS = "GameCore::Definition::"
RECORDS = ROOT / "docs/functions/definition_accessors.tsv"


def flags(field, body, setter):
    # DW_AT_bit_offset on this build counts from the high end of a byte.
    bit = 7 - field["bit_offset"]
    offset = field["offset"]
    if field["bit_size"] != 1 or not 0 <= bit < 8:
        return False
    if not setter:
        shift = "" if not bit else f"; shr al,{1 if bit == 1 else hex(bit)}"
        return body == f"mov al,BYTE PTR [rdi+{offset:#x}]; and al,{1 << bit:#x}{shift}; ret"

    # A group of flags may be updated together in a byte, word or dword.
    match = re.search(r"(BYTE|WORD|DWORD) PTR \[rdi\+(0x\w+)\]", body)
    if not match:
        return False
    size, start = match.groups()
    width, output = {"BYTE": (8, "al"), "WORD": (16, "ax"), "DWORD": (32, "eax")}[size]
    index = 8 * (offset - int(start, 16)) + bit
    if not 0 <= index < width:
        return False
    mask = hex(((1 << width) - 1) ^ (1 << index))
    mem = match[0]
    result, arg = ("al", "sil") if width == 8 else ("eax", "esi")
    load = "movzx" if width == 16 else "mov"
    prefix = f"{load} {result},{mem}; "
    shift = "" if not index else f"shl {arg},{index:#x}; "
    if index == 1:
        shift = f"add {arg},{arg}; "
    clear = f"and {result},{mask}; "
    merge = f"or {result},{arg}; "
    end = f"mov {mem},{output}; ret"
    variants = [prefix + shift + clear + merge + end]
    if width == 32:
        variants.append(f"mov eax,{mask}; and eax,{mem}; " + shift + merge + end)
    if width != 8 and index in (1, 2, 3):
        variants.append(prefix + clear + f"lea eax,[rax+rsi*{1 << index}]; " + end)
    return body in variants


def matches(field, body, raw, setter):
    offset, kind = field["offset"], field["type"]
    mode = "set" if setter else "get"
    mem = f"[rdi+{offset:#x}]"
    if kind in ("int32", "uint32"):
        return decode(raw) == Access(mode, offset, 4)
    if kind == "bool":
        return flags(field, body, setter)
    if kind == "float":
        return body == (f"movss DWORD PTR {mem},xmm0; ret" if setter else f"movss xmm0,DWORD PTR {mem}; ret")
    if re.fullmatch(r"const GameCore::Definition::\w+ \*", kind):
        return body == (f"mov QWORD PTR {mem},rsi; ret" if setter else f"mov rax,QWORD PTR {mem}; ret")
    adjust = f"add rdi,{offset:#x}" if offset != 128 else "sub rdi,0xffffffffffffff80"
    body = re.sub(r"(call|jmp) [0-9a-f]+ <", r"\1 <", body)
    if re.fullmatch(r"GameCore::Optional<(?:int|bool|float)>", kind):
        if setter:
            return body == f"{adjust}; jmp <{kind}::operator=({kind} const&)@plt>"
        return body == (f"push rbx; mov rbx,rdi; add rsi,{offset:#x}; "
                        f"call <{kind}::Optional({kind} const&)@plt>; mov rax,rbx; pop rbx; ret")
    if kind.startswith(NS) and kind.endswith("ReferenceCollection"):
        collection = NS + "DefinitionReferenceCollection<" + kind.removesuffix("ReferenceCollection") + ">"
        if setter:
            return body == f"{adjust}; jmp <{collection}::operator=({collection}&&)@plt>"
        return body in (f"lea rax,{mem}; ret", f"{adjust}; mov rax,rdi; ret")
    return False


def verify(native, selected):
    path = native.folder / "types.jsonl"
    require(digest(path) == TYPES, "wrong XP2 DWARF")
    with native.image.open("rb") as binary, path.open() as types:
        for line in types:
            if NS not in line:
                continue
            owner = json.loads(line)
            name = owner["name"]
            if not name.startswith(NS) or not name[len(NS):].isidentifier():
                continue
            fields = [m for m in owner["members"] if m["kind"] == "field" and not m["static"]]
            for m in owner["members"]:
                if m["kind"] != "method" or m["static"] or m["volatile"]:
                    continue
                for addr in m.get("rvas", []):
                    rva = hex(addr)
                    if rva not in selected:
                        continue
                    setter = m["name"].startswith("Set")
                    if setter:
                        if m["const"] or len(m["params"]) != 1 or m["type"] != "void":
                            continue
                        kind = m["params"][0]["type"]
                    else:
                        if not m["const"] or m["params"] or not m["name"].startswith(("Get", "Is")):
                            continue
                        kind = m["type"]
                    require(len(native.raw[rva]) == 1, f"{rva}: ambiguous ELF method")
                    symbol, size = native.raw[rva][0]
                    require(symbol == m["linkage"], f"{rva}: ELF and DWARF disagree")
                    body = "; ".join(native.body(rva))
                    binary.seek(addr)
                    raw = binary.read(size)
                    eligible = []
                    for field in fields:
                        expected = field["type"]
                        if expected.endswith("ReferenceCollection"):
                            expected = expected + " &&" if setter else "const " + expected + " &"
                        if setter and expected.startswith("GameCore::Optional<"):
                            expected = "const " + expected + " &"
                        if kind == expected and matches(field, body, raw, setter):
                            eligible.append(field)
                    if len(eligible) == 1:
                        yield rva, name[len(NS):], m, eligible[0]


def caller(rva, owner, method, field):
    # Compile calls using the exact signedness and reference qualifiers.
    kind = field["type"].replace("GameCore::Optional", "std::optional")
    kind = {"int32": "std::int32_t", "uint32": "std::uint32_t"}.get(kind, kind)
    operation = method["name"]
    row = NS + owner
    if method["const"]:
        result = "const " + kind + "&" if kind.endswith("ReferenceCollection") else kind
        return (f"static_assert(std::is_same_v<decltype(&{row}::{operation}), {result} ({row}::*)() const>);\n"
                f'extern "C" {result} check_{rva}(const {row}* row) {{ return row->{operation}(); }}')
    param = kind
    if kind.endswith("ReferenceCollection"):
        param += "&&"
    if kind.startswith("std::optional"):
        param = f"const {kind}&"
    return (f"static_assert(std::is_same_v<decltype(&{row}::{operation}), void ({row}::*)({param})>);\n"
            f'extern "C" void check_{rva}({row}* row, {param} input) '
            f'{{ row->{operation}(std::forward<decltype(input)>(input)); }}')


def compile_calls(entries):
    modules = {row["rva"]: row["module"] for row in read(ROOT / "docs/scaffold_inventory.tsv")}
    headers = sorted({modules[rva] for rva, *_ in entries})
    lines = [f'#include "{path}.hpp"' for path in headers]
    # The accessor definitions live in the native source files now. Include
    # them in this generated translation unit so Clang can inspect and inline
    # the same implementations while compiling the comparison probes.
    lines.extend(f'#include "{path}.cpp"' for path in headers)
    lines.extend(caller(*entry) for entry in entries)
    with tempfile.TemporaryDirectory(dir=ROOT / "target") as tmp:
        source = Path(tmp) / "accessors.cpp"
        source.write_text("\n".join(lines))
        obj = source.with_suffix(".o")
        layout = subprocess.check_output(
            ["clang++-18", "-std=c++20", "-O2", *eastl_flags(), "-I", ROOT / "include", "-I", ROOT / "src", "-Wno-return-type-c-linkage",
             "-Xclang", "-fdump-record-layouts", "-c", source, "-o", obj], text=True)
        asm = subprocess.check_output(["objdump", "-dr", "-Mintel", "--no-show-raw-insn", obj], text=True)
    offsets = {}
    for block in layout.split("*** Dumping AST Record Layout"):
        owner = re.match(r"\s*0 \| class GameCore::Definition::(\w+)\n", block)
        if owner:
            for offset, member in re.findall(r"^ +(\d+) \|   \S.* (m_\w+)$", block, re.M):
                offsets[owner[1], member] = int(offset)
    bodies = {}
    for rva, block in re.findall(r"<check_(0x\w+)>:\n([^\n]+(?:\n[^\n]+)*)", asm):
        instructions = []
        for line in block.splitlines():
            if "nop" in line:
                continue
            _, op = line.split(":", 1)
            instructions.append(" ".join(op.split()))
        end = re.search(r"^ +([0-9a-f]+):\s+ret$", block, re.M)
        require(end, rva)
        bodies[rva] = re.sub(rf" {end[1]} <check_{rva}\+0x[0-9a-f]+>", " end", "; ".join(instructions))
    return offsets, bodies


def compiled_body(kind, getter, offset):
    mem = f"[rdi+{offset:#x}]"
    if kind in ("int32", "uint32"):
        return f"mov eax,DWORD PTR {mem}; ret" if getter else f"mov DWORD PTR {mem},esi; ret"
    if kind == "float":
        return f"movss xmm0,DWORD PTR {mem}; ret" if getter else f"movss DWORD PTR {mem},xmm0; ret"
    if kind == "bool":
        return f"movzx eax,BYTE PTR {mem}; ret" if getter else f"mov BYTE PTR {mem},sil; ret"
    if kind.endswith("*"):
        return f"mov rax,QWORD PTR {mem}; ret" if getter else f"mov QWORD PTR {mem},rsi; ret"
    if kind.startswith("GameCore::Optional"):
        if kind == "GameCore::Optional<bool>":
            return (f"movzx eax,WORD PTR {mem}; ret" if getter else
                    f"movzx eax,WORD PTR [rsi]; mov WORD PTR {mem},ax; ret")
        return (f"mov rax,QWORD PTR {mem}; ret" if getter else
                f"mov rax,QWORD PTR [rsi]; mov QWORD PTR {mem},rax; ret")
    require(kind.endswith("ReferenceCollection"), kind)
    if getter:
        return f"lea rax,{mem}; ret"
    # libstdc++ steals the three pointers, empties the source and releases
    # the old allocation. The conditional tail call relocates to delete.
    return (f"lea rax,{mem}; cmp rax,rsi; je end; mov rax,rdi; mov rdi,QWORD PTR {mem}; "
            f"movups xmm0,XMMWORD PTR [rsi]; movups XMMWORD PTR [rax+{offset:#x}],xmm0; "
            f"mov rcx,QWORD PTR [rsi+0x10]; mov QWORD PTR [rax+{offset+16:#x}],rcx; "
            "xorps xmm0,xmm0; movups XMMWORD PTR [rsi],xmm0; mov QWORD PTR [rsi+0x10],0x0; "
            "test rdi,rdi; jne end; R_X86_64_PLT32 _ZdlPv-0x4; ret")


def review():
    records = {row["rva"]: row for row in read(RECORDS)}
    entries = list(verify(Native(), records))
    require(len(entries) == len(records) == 2134, "incomplete accessor coverage")
    offsets, bodies = compile_calls(entries)
    for rva, owner, method, field in entries:
        row = records.pop(rva)
        require(row["implementation"] == NS + owner + "::" + method["name"], rva)
        require(row["limits"].startswith(f'{field["name"]} at XP2 {field["offset"]:#x}'), rva)
        offset = offsets[owner, field["name"]]
        actual = bodies[rva]
        expected = compiled_body(field["type"], method["const"], offset)
        require(actual == expected, f"{rva}: {actual} != {expected}")
    require(not records, f"unverified accessors {list(records)}")
    print(f"{len(entries)} native and compiled definition accessors verified")


if __name__ == "__main__":
    review()
