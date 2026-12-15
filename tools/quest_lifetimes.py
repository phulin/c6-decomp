"""Check XP2 quest allocation, subscription and release against DWARF and Clang."""
from collections import defaultdict
import json
import re

from class_assembly import read_tsv
from effect_lifetimes import emitted
from handler_assembly import SLOTS, check_plt, check_slots, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES, trace
from special_members import Native, objdump

NS = "GameCore::Quests::Logic::"
BASE = NS + "BaseQuest"
HANDLE = "GameCore::Message::Handle"
DROP = HANDLE + "::~Handle()"
END = BASE + "::~BaseQuest()"
UNSUB = HANDLE + "::Unsubscribe()"


def registration(native, address, owner, size, imports):
    body = native.body(address)
    i, = [i for i, op in enumerate(body) if f"<{owner}::{owner.split('::')[-1]}()@plt>" in op]
    imports[int(body[i].split()[1], 16)] = symbol(owner, "C2")
    require(body[i-8] == f"mov edi,{size:#x}" and "operator new(" in body[i-3]
            and body[i-2:i] == ("mov r12,rax", "mov rdi,r12")
            and body[i+1:i+4] == ("mov rdi,QWORD PTR [r15]", "mov QWORD PTR [r15],r12", "test rdi,rdi")
            and body[i+5:i+7] == ("mov rax,QWORD PTR [rdi]", "call QWORD PTR [rax+0x8]")
            and body[i+10] == "mov rdi,QWORD PTR [rax]"
            and body[i+16] == f"jmp 1e4b7b0 <{BASE}::SubscribeToSignals()@plt>"
            and body[-4] == "mov esi,r14d" and body[-5] == "mov rdi,r12"
            and "operator delete(void*," in body[-3] and "_Unwind_Resume" in body[-1], address)


def subscription(body, owner, fields):
    # Each callback is bound to this, subscribed and moved into a particular handle.
    moves = [i for i, op in enumerate(body) if "Handle::operator=" in op]
    require(len(moves) == len(fields) and any("GetSignals()" in op for op in body), owner)
    start = 0
    for field, i in zip(fields, moves):
        callback = field["name"][2:].removesuffix("Handle")
        offset = hex(field["offset"])
        part = body[start:i]
        reg = "r14" if "mov r14,rdi" in body[:9] else "rbx"
        require("mov " + reg + ",rdi" in body[:9] and "mov rsi," + reg in part
                and any(f"<{owner}::{callback}(" in op for op in part)
                and sum(">::Subscribe(" in op for op in part) == 1
                and (part[-2:] == (f"lea rdi,[{reg}+{offset}]", "mov rsi,rsp") or
                     part[-3:] == (f"add {reg},{offset}", "mov rsi,rsp", f"mov rdi,{reg}"))
                and body[i+1:i+3] == ("mov rdi,rsp", f"call 1fb9748 <{DROP}@plt>"), field["name"])
        start = i + 3
    if owner == BASE:
        require("call QWORD PTR [rax+0x40]" in body[start:], owner)


def host(types):
    sources = []
    offsets = []
    probes = ["using namespace GameCore::Quests::Logic;",
              'extern "C" void drop(BaseQuest* p) { delete p; }']
    for owner, layout in types.items():
        name = layout["short_name"]
        sources.append(ROOT / f"src/GameCore/Quests/Logic/{name}.cpp")
        probes.append(f'static_assert(sizeof({name}) == {layout["size"]});')
        for m in layout["members"]:
            if m["kind"] == "field" and not m.get("artificial"):
                offsets.append(f'static_assert(__builtin_offsetof({name}, {m["name"]}) == {m["offset"]});')
        if owner != BASE:
            probes.append(f'extern "C" BaseQuest* make_{name}() {{ return new {name}; }}')
    probes += ['#pragma clang diagnostic ignored "-Winvalid-offsetof"',
               "namespace GameCore::Quests::Logic { struct QuestLifetimeTest {", *offsets, "}; }"]
    return emitted(sources, [], probes)


def calls(ops):
    return [op.split()[1] for op in ops if op.startswith(("call _", "jmp _"))]


def check():
    native = Native()
    types = native.folder / "types.jsonl"
    slots = native.folder.parent / "graph/slots.tsv"
    require(digest(types) == TYPES and digest(slots) == SLOTS, "unexpected XP2 indexes")
    with types.open() as stream:
        layouts = {t["name"]: t for line in stream if BASE in line
                   and (t := json.loads(line))["name"].startswith(NS)}
    tables = defaultdict(list)
    for row in read_tsv(slots):
        if row["owner"] in layouts:
            tables[row["owner"]].append(row)
    callers = {m[1]: addr for addr, labels in native.symbols.items() for label in labels
               if (m := re.fullmatch(r"void GameCore::Quests::Manager::AllocateAndRegisterQuest<("
                                     + NS + r"\w+)>\(GameCore::QuestTypes\)", label))}
    require(len(layouts) == 9 and callers.keys() == layouts.keys() - {BASE}, "quest roster")
    got = {int(addr, 16): name for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    imports = {0x1e17530: symbol(BASE, "C2"), 0x1f15b70: symbol(BASE, "D2"),
               0x1e7c580: symbol(HANDLE, "C1"), 0x1f63960: symbol(HANDLE, "11Unsubscribe"),
               0x1e4b7b0: symbol(BASE, "18SubscribeToSignals"), 0x1e79f60: "_ZdlPv",
               0x1e713d0: "_ZN8GameCore7Message6HandleaSEOS1_"}
    code = host(layouts)
    require(code["drop"][-3:] == ("mov rax,QWORD PTR [rdi]", "jmp QWORD PTR [rax+0x8]", "ret"), "delete")
    for owner, layout in layouts.items():
        name = layout["short_name"]
        derived = owner != BASE
        members = {m["name"]: m for m in layout["members"]}
        fields = [m for m in members.values() if m["kind"] == "field" and not m.get("artificial")]
        offsets = [f["offset"] for f in fields]
        require([(b["name"], b["offset"]) for b in layout["bases"]] == ([(BASE, 0)] if derived else [])
                and all(f["type"] == HANDLE for f in fields)
                and offsets == list(range(40 if derived else 8, layout["size"], 16))
                and bool(members[name].get("artificial")) == derived, owner)
        ctor = hex(members[name]["rva"])
        end, delete = map(hex, members["~" + name]["rvas"])
        check_slots(tables[owner], end, delete)
        sub = hex(members["SubscribeToSignals_Impl" if derived else "SubscribeToSignals"]["rva"])
        subscription(native.body(sub), owner, fields)
        for addr, variants in [(ctor, ["C2"]), (end, ["D1", "D2"]), (delete, ["D0"])]:
            require(sorted(s for s, _ in native.raw[addr]) == [symbol(owner, v) for v in variants], addr)
        init = [(0, BASE + "::BaseQuest()")] if derived else []
        finish = [(0, END)] if derived else []
        first = [(o, HANDLE + "::Handle()") for o in offsets]
        last = [(o, DROP) for o in reversed(offsets)] + finish
        pads = [{tuple(last[i:] + [("exception", "_Unwind_Resume")])} for i in range(1, len(last))]
        require(trace(native, ctor, owner, got) == (init + [(0, "vptr")] + first, pads), ctor)
        require(trace(native, end, owner, got) == ([(0, "vptr")] + [(o, UNSUB) for o in offsets] + last,
                [{tuple(last + [("exception", "__clang_call_terminate")])}]), end)
        n = len(offsets)
        host_init = ([symbol(BASE, "C2")] if derived else []) + [symbol(HANDLE, "C1")] * n
        host_end = [symbol(HANDLE, "11Unsubscribe")] * n + [symbol(HANDLE, "D1")] * n
        if derived:
            host_end.append(symbol(BASE, "D2"))
        require(calls(code[symbol(owner, "C2")]) == host_init + [symbol(HANDLE, "D1")] * (n-1)
                + ([symbol(BASE, "D2")] if derived else []) + ["_Unwind_Resume"], ctor)
        require(calls(code[symbol(owner, "D1")]) == host_end + ["__clang_call_terminate"], end)
        deleting = code[symbol(owner, "D0")]
        if not derived:
            require(native.body(delete) == deleting == ("ud2",), delete)
            continue
        require(tables[owner][8]["target"] == sub, sub)
        registration(native, callers[owner], owner, layout["size"], imports)
        require(trace(native, delete, owner, got) == ([(0, owner + "::~" + name + "()"),
                                                       (0, "operator delete(void*)")], []), delete)
        imports[int(native.body(delete)[2].split()[1], 16)] = symbol(owner, "D2")
        require(calls(code["make_" + name]) == ["_Znwm", symbol(owner, "C2"), "_ZdlPv", "_Unwind_Resume"]
                and calls(deleting) == [symbol(owner, "D1"), "_ZdlPv"], name)
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
        image.seek(0x1fb9748)
        require(image.read(2) == b"\xff\x25" and
                got[0x1fb974e + int.from_bytes(image.read(4), "little", signed=True)] == symbol(HANDLE, "D1"), DROP)
    print("Verified 9 quest lifetimes, subscription layouts, 8 registration callers and abstract D0 trap")


if __name__ == "__main__":
    check()
