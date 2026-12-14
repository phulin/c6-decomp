"""Check XP2 collection construction, teardown and the corresponding standalone callers."""
import json
from class_assembly import read_tsv
from handler_assembly import SLOTS, symbol
from inventory import ROOT, digest, require
from special_members import Native, compile_probe, relocated_body

# Factory Create, allocate_shared, constructor, complete destructor, deleting destructor.
ENTRIES = {
    "AllCapitalCities": ("0x2457720", "0x2457a60", "0x2457d30", "0x233e120", "0x233e190"),
    "OwnerPlayer": ("0x2460880", "0x2460bc0", "0x2460e90", "0x2430d70", "0x2430da0"),
    "OwnerUnit": ("0x2461110", "0x2461460", "0x2461720", "0x2430dc0", "0x2430df0"),
    "TeamCapitalCities": ("0x2465500", "0x2465840", "0x2465b10", "0x23425a0", "0x2342610"),
    "TeamUnits": ("0x2467070", "0x24673b0", "0x2467680", "0x2342f40", "0x2342fb0"),
    "PlayerUnitCombatResults": ("0x256f520", "0x256f860", "0x256fb30", "0x239fbd0", "0x239fc30"),
    "TeamCities": ("0x256feb0", "0x2570200", "0x25704c0", "0x239fe30", "0x239fea0"),
    "TeamDistricts": ("0x2570780", "0x2570ac0", "0x2570d90", "0x23a0230", "0x23a02a0"),
    "AllCapturedCities": ("0x24582d0", "0x2458610", "0x24588e0", "0x233e560", "0x233e5c0"),
    "AllTeams": ("0x245a010", "0x245a360", "0x245a630", "0x233ed60", "0x233ee00"),
    "MajorOpposingTeams": ("0x245d8d0", "0x245dc10", "0x245dee0", "0x2340060", "0x2340100"),
    "TeamCapturedCities": ("0x2465dd0", "0x2466110", "0x24663e0", "0x2342990", "0x23429f0"),
    "PlayerCapturedCities": ("0x256bcc0", "0x256c000", "0x256c2d0", "0x239e6d0", "0x239e770"),
}


def probe(name):
    context = "events::PlotEvents" if name == "PlayerUnitCombatResults" else "collections::Roster"
    return f'''#include "GameEffects/Collections/{name}.hpp"
using GameEffects::Collections::{name};
extern "C" void make_{name}(void* storage, c6::modifiers::{context}& roster) {{
    new(storage) {name}(roster);
}}
extern "C" void destroy_{name}({name}* p) {{ p->~{name}(); }}
extern "C" void release_{name}({name}* p) {{ delete p; }}
'''


def main():
    native = Native()
    slots = native.folder.parent / "graph/slots.tsv"
    require(digest(slots) == SLOTS, "unexpected XP2 vtable index")
    types = {}
    with (native.folder / "types.jsonl").open() as stream:
        for line in stream:
            if "GameEffects::Collections::" in line:
                row = json.loads(line)
                if row["name"].removeprefix("GameEffects::Collections::") in ENTRIES:
                    types[row["name"]] = row
    tables = {owner: {} for owner in types}
    for row in read_tsv(slots):
        if row["owner"] in tables and row["subobject"] == "0":
            tables[row["owner"]][row["slot"]] = row["target"]

    callers = {entry: [] for fields in ENTRIES.values() for entry in fields[1:3]}
    with (slots.parent / "direct.tsv").open() as stream:
        for line in stream:
            fields = line.split("\t")
            if fields[4] in callers:
                callers[fields[4]].append(fields[0])

    source = "".join(map(probe, ENTRIES)) + '''
extern "C" void release_base(c6::modifiers::SimpleCollection* p) { delete p; }
'''
    code = compile_probe(source, ROOT / "include", compiler="clang++-18",
                         flags=("-Wno-inconsistent-missing-override",))
    require(relocated_body(code["release_base"], {}) == bytes.fromhex("4885ff7406488b07ff6008c3"),
            "standalone base deletion must use the deleting slot")
    for name, (factory, allocate, ctor, complete, deleting) in ENTRIES.items():
        require(callers[ctor] == [allocate] and callers[allocate] == [factory], f"{name}: factory chain")
        owner = "GameEffects::Collections::" + name
        row = types[owner]
        require([(b["decl"], b["offset"]) for b in row["bases"]] ==
                [("public GameEffects::Collections::SimpleCollection", 0)], owner)
        table = tables[owner]
        require(table["0x50"] == complete and table["0x58"] == deleting and table["0x0"] == "0x23270e0",
                f"{owner}: unexpected XP2 slots")
        destructors = ["D2"] if name in ("OwnerPlayer", "OwnerUnit") else ["D1", "D2"]
        for addr, variants in ((ctor, ["C2"]), (complete, destructors), (deleting, ["D0"])):
            require(sorted(s for s, _ in native.raw[addr]) == [symbol(owner, v) for v in variants], addr)
        require(any("::allocate_shared<" in op and owner in op for op in native.body(factory)) and
                "call QWORD PTR [rax]" in native.body(factory), factory)
        alloc = native.body(allocate)
        call = next(i for i, op in enumerate(alloc) if owner + "::" + name + "()@plt" in op)
        require("add r15,0x18" in alloc[:call] and alloc[call - 1] == "mov rdi,r15", allocate)
        if name in ("TeamCapturedCities", "PlayerCapturedCities", "PlayerUnitCombatResults"):
            # The nested object starts at +0x18. The ID at +0x58 is in the +0x68 zero store.
            require("movups XMMWORD PTR [rbx+0x68],xmm0" in alloc[:call] and
                    "xorps xmm0,xmm0" in alloc[call - 12:call] and
                    not any("[rbx+0x58]" in op for op in native.body(ctor)), name)
        if name == "TeamCapturedCities":
            require(table["0x78"] == "0x2342a40" and
                    "call QWORD PTR [rax+0x78]" in native.body(table["0x0"]) and
                    not any("+0x58]" in op or "GetOwner()" in op for op in native.body(table["0x78"])),
                    "team initialization no longer leaves the factory value alone")
        handles = [m["offset"] for m in row["members"] if m.get("type") == "GameCore::Message::Handle"
                   and m["kind"] == "field"]
        for addr, method in ((ctor, "Handle"), (complete, "Unsubscribe")):
            require(sum(f"::Handle::{method}()@plt" in op for op in native.body(addr)) == len(handles), addr)
        if name in ("OwnerPlayer", "OwnerUnit"):
            require(not handles and "movups XMMWORD PTR [rbx+0x58],xmm0" in native.body(ctor)
                    and any("::~shared_ptr()@plt" in op for op in native.body(complete)), name)
        else:
            require(len(handles) in (1, 2, 3), name)
        require(sum("::Handle::~Handle()@plt" in op for op in native.body(complete)) == 2 * len(handles),
                complete)
        # Relocate the local delete caller's non-null arm to the native D0 address.
        # The native and local base classes differ, so check direct calls separately.
        d1 = symbol(owner, "D1")
        c1 = symbol(owner, "C1")[:-1] + "RN2c69modifiers11collections6RosterE"
        if name == "PlayerUnitCombatResults":
            c1 = symbol(owner, "C1")[:-1] + "RN2c69modifiers6events10PlotEventsE"
        for caller, target in (("make_", c1), ("destroy_", d1)):
            require(relocated_body(code[caller + name], {target: 5}) == bytes.fromhex("e900000000"), name)
        ops = native.body(deleting)
        require(owner + "::~" + name + "()@plt" in ops[2] and "operator delete(void*)@plt" in ops[-1], deleting)
        targets = {d1: int(ops[2].split()[1], 16), "_ZdlPv": int(ops[-1].split()[1], 16)}
        start = int(deleting, 16)
        local = relocated_body(code["release_" + name], {k: v - start + 5 for k, v in targets.items()})
        with native.image.open("rb") as image:
            image.seek(start)
            require(local == bytes.fromhex("4885ff7412") + image.read(18) + b"\xc3", deleting)
    print(f"Verified {len(ENTRIES)} collection factories, XP2 lifetime entries and Clang caller probes.")


if __name__ == "__main__":
    main()
