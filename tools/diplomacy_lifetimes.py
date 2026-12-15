"""Verify Linux XP2 diplomacy leaf lifetimes and Clang's registered factory cleanup."""
from collections import defaultdict
import json
import re

from class_assembly import read_tsv
from effect_lifetimes import emitted
from handler_assembly import DELETE, SLOTS, check_plt, check_slots, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, objdump

ACTION = "GameCore::Diplomacy::Action::"
STATEMENT = "GameCore::Diplomacy::Statement::"
# Leaf slot zero is the base's complete destructor. Slot one is the leaf D0.
BASES = {
    ACTION + "Instance": ("0x290e1b0", 0x1e37bc0),
    STATEMENT + "Instance": ("0x2918110", 0x1facf10),
    STATEMENT + "ProposeAction": ("0x291b980", 0x1f25320),
    STATEMENT + "MakeDeal": ("0x291b2b0", 0x1e45450),
}
TYPE = "NS1_5Types4TypeE"
SAVE = ("push rbx", "mov rbx,rdi")
RESTORE = ("mov rdi,rbx", "pop rbx")


def host(leaves):
    probes = ['#pragma clang diagnostic ignored "-Winvalid-offsetof"']
    for ns, fn in [(ACTION, "dropAction"), (STATEMENT, "dropStatement")]:
        probes.append(f'extern "C" void {fn}({ns}Instance* p) {{ delete p; }}')
    for owner, layout in leaves.items():
        base = layout["bases"][0]["name"]
        probes.append(f'static_assert(std::is_base_of_v<{base}, {owner}>);')
        if owner.startswith(ACTION):
            probes.append(f'static_assert(sizeof({owner}) == {layout["size"]});')
            for field in layout["members"]:
                if field["kind"] == "field":
                    probes.append(f'static_assert(__builtin_offsetof({owner}, {field["name"]}) == {field["offset"]});')
    sources = list((ROOT / "src/GameCore/Diplomacy/Statement").glob("*.cpp"))
    sources.append(ROOT / "src/GameCore/Messages/DiplomacyDeal.cpp")
    return emitted(sources, [], probes)


def factory(native, owner, layout, imports):
    name = layout["short_name"]
    ns = owner.removesuffix(name)
    addr, = [hex(m["rva"]) for m in layout["members"] if m["name"] == "Create"
             and m.get("rva") and f"{owner}::Create({ns}Types::Type)" in native.symbols[hex(m["rva"])]]
    body = native.body(addr)
    require(len(body) == 32 and body[:6] == (
        "push rbp", "push r14", "push rbx", "mov ebp,edi",
        "call 1e316e0 <Platform::GetMemBlockType()@plt>", "mov r14d,eax")
        and body[7] == f'mov edi,{layout["size"]:#x}'
        and body[8:11] == body[24:27] and body[6].split("# ")[1] == body[23].split("# ")[1]
        and body[11:16] == ("mov esi,r14d",
            "call 1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>",
            "mov rbx,rax", "mov rdi,rbx", "mov esi,ebp")
        and body[16].endswith(f"<{owner}::{name}({ns}Types::Type)@plt>")
        and body[17:23] == ("mov rax,rbx", "pop rbx", "pop r14", "pop rbp", "ret", "mov rbp,rax")
        and body[27:] == ("mov rdi,rbx", "mov esi,r14d",
            "call 1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>",
            "mov rdi,rbp", "call 1f76d40 <_Unwind_Resume@plt>"), addr)
    imports[int(body[16].split()[1], 16)] = symbol(owner, "C2")[:-1] + TYPE


def constructor(native, owner, layout, base, got, imports):
    name = layout["short_name"]
    addr, = [hex(m["rva"]) for m in layout["members"] if m["name"] == name
             and m.get("rva") and any(s.endswith("C1E" + TYPE) for s, _ in native.raw[hex(m["rva"])])]
    require(sorted(s for s, _ in native.raw[addr]) ==
            [symbol(owner, v)[:-1] + TYPE for v in ("C1", "C2")], addr)
    code = native.body(addr)
    first = name == "FirstMeeting"
    i = 4 if first else 2
    imports[int(code[i].split()[1], 16)] = symbol(base, "C2")[:-1] + TYPE
    table = "_ZTV" + symbol(owner, "")[2:-1]
    require(code[i+1].startswith("mov rax,QWORD PTR [rip+") and
            got[int(code[i+1].split("# ")[1].split()[0], 16)] == table and
            code[i+2:i+4] == ("add rax,0x10", "mov QWORD PTR [rbx],rax"), addr)
    if first:
        require(code[:4] == ("push r14", "push rbx", "push rax", "mov rbx,rdi")
                and code[8:] == ("lea rdi,[rbx+0x38]", "call 1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>",
                    "add rsp,0x8", "pop rbx", "pop r14", "ret", "mov r14,rax", "mov rdi,rbx",
                    f"call 1facf10 <{base}::~Instance()@plt>", "mov rdi,r14", "call 1f76d40 <_Unwind_Resume@plt>"), addr)
        return ()
    stores = ()
    if owner.startswith(ACTION):
        stores = {
            "SetFriend": ("mov WORD PTR [rbx+0x28],0x0",),
            "SetWarState": ("mov DWORD PTR [rbx+0x28],0xffffffff", "mov BYTE PTR [rbx+0x2c],0x0"),
            "SetPromise": ("mov QWORD PTR [rbx+0x28],0xffffffffffffffff", "mov BYTE PTR [rbx+0x30],0x0"),
        }.get(name, ("mov BYTE PTR [rbx+0x28],0x0",))
    require(code[:2] == SAVE and code[6:] == stores + ("pop rbx", "ret"), addr)
    return stores


def verify_host(code, owner, stores):
    ns = ACTION if owner.startswith(ACTION) else STATEMENT
    end = symbol(owner, "D1")
    require(code[symbol(owner, "D0")] == SAVE + ("call " + end,) + RESTORE + ("jmp _ZdlPv",)
            and code[end] == ("jmp " + symbol(ns + "Instance", "D2"),), owner)
    ctor, = [k for k in code if k in (symbol(owner, "C1")[:-1] + TYPE, symbol(owner, "C1")[:-1] + "j")]
    prefix = "_ZSt11make_uniqueI" + symbol(owner, "")[2:-1] + "J"
    make, = [ops for key, ops in code.items() if key.startswith(prefix)]
    require(make[6] == "call _Znwm" and make[10] == "call " + ctor and
            make[-4:] == ("mov rdi,r14", "call _ZdlPv", "mov rdi,rbx", "call _Unwind_Resume"), owner)
    if ns == ACTION:
        require(code[ctor] == SAVE + ("call " + symbol(ACTION + "Instance", "C2")[:-1] + "j",
                "mov _ZTV" + symbol(owner, "")[2:-1], "add rax,0x10", "mov QWORD PTR [rbx],rax")
                + stores + ("pop rbx", "ret"), owner)


def check():
    native = Native()
    types = native.folder / "types.jsonl"
    slots = native.folder.parent / "graph/slots.tsv"
    require(digest(types) == TYPES and digest(slots) == SLOTS, "unexpected XP2 indexes")
    with types.open() as stream:
        layouts = {t["name"]: t for line in stream if "GameCore::Diplomacy::" in line
                   and (t := json.loads(line))["name"] in (ACTION + t["short_name"], STATEMENT + t["short_name"])}
    leaves = {k: v for k, v in layouts.items() if k not in BASES and k != ACTION + "StatementResult"}
    require(len(leaves) == 24, "unexpected diplomacy roster")
    tables = defaultdict(list)
    for row in read_tsv(slots):
        if row["owner"] in leaves:
            tables[row["owner"]].append(row)
    got = {int(addr, 16): name for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    imports = {DELETE: "_ZdlPv"}
    defaults = {}
    for owner, layout in leaves.items():
        parent, = layout["bases"]
        base = parent["name"]
        require(parent["offset"] == 0 and parent["decl"] == "public " + base, owner)
        complete, plt = BASES[base]
        imports[plt] = symbol(base, "D2")
        entries = ("D2",) if base == STATEMENT + "MakeDeal" else ("D1", "D2")
        require(sorted(s for s, _ in native.raw[complete]) == [symbol(base, v) for v in entries], base)
        delete, = [hex(m["rva"]) for m in layout["members"] if m["name"] == "~" + layout["short_name"]]
        check_slots(tables[owner], complete, delete)
        require(native.raw[delete] == [(symbol(owner, "D0"), 18)] and native.body(delete) == SAVE +
                (f'call {plt:x} <{base}::~{layouts[base]["short_name"]}()@plt>',) + RESTORE +
                ("jmp 1e79f60 <operator delete(void*)@plt>",), delete)
        factory(native, owner, layout, imports)
        defaults[owner] = constructor(native, owner, layout, base, got, imports)
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
    code = host(leaves)
    for drop in ("dropAction", "dropStatement"):
        require(code[drop][-3:] == ("mov rax,QWORD PTR [rdi]", "jmp QWORD PTR [rax+0x8]", "ret"), drop)
    for owner in leaves:
        verify_host(code, owner, defaults[owner])
    print("Verified 24 diplomacy leaf constructor pairs, factory unwind paths and virtual deletes")


if __name__ == "__main__":
    check()
