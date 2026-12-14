"""Verify typed XP2 definition accessors against the complete native functions."""
from collections import Counter, defaultdict
import json
from pathlib import Path
import re

from accessors import Access, decode, read
from inline_assembly import Listings
from inventory import MODULE, ROOT, digest, require
from xp2 import evidence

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


def verify(folder, selected):
    listings = Listings(folder)
    image = folder.parents[2] / "c6-assets-linux/libGameCore_XP2.so"
    require(digest(image) == MODULE, "wrong Linux XP2 image")
    symbols = defaultdict(list)
    for row in read(folder.parent / "graph/symbols.tsv"):
        if row["rva"] in selected:
            symbols[row["rva"]].append(row)
    with image.open("rb") as binary, (folder / "types.jsonl").open() as types:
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
                    if len(symbols[rva]) != 1:
                        continue
                    symbol, = symbols[rva]
                    if not symbol["symbol"].startswith(name + "::" + m["name"] + "("):
                        continue
                    start, length = listings.index[rva]
                    listing = listings.data[start:start + length].decode()
                    body = "; ".join(" ".join(row.split(": ", 1)[1].split()) for row in listing.splitlines())
                    binary.seek(addr)
                    raw = binary.read(int(symbol["size"]))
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


if __name__ == "__main__":
    records = {row["rva"]: row for row in read(RECORDS)}
    for rva, owner, method, field in verify(evidence(), records.copy()):
        row = records.pop(rva)
        require(row["implementation"] == NS + owner + "::" + method["name"], rva)
        require(field["name"] in row["limits"].split(), rva)
    require(not records, f"unverified accessors {list(records)}")
    print(f"{sum(1 for row in read(RECORDS))} definition accessors verified")
