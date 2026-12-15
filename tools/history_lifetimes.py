"""Verify XP2 history registration, virtual dispatch and the 39 implicit lifetimes."""
from collections import defaultdict
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from handler_assembly import SLOTS, check_plt, check_slots, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, eastl_flags, objdump

NS = "GameCore::Game::History::"
BASE = NS + "IHistoricMomentDispatcher"
REGISTRY = f"GameCore::StaticRegistry<{BASE}>"
MODULES = ("Manager", "Religion", "Units", "Cities", "ClimateTrade", "Results", "Construction")


def check_types(native):
    path = native.folder / "types.jsonl"
    tables = native.folder.parent / "graph/slots.tsv"
    require(digest(path) == TYPES and digest(tables) == SLOTS, "wrong DWARF or vtable index")
    methods = {}
    with path.open() as stream:
        for line in stream:
            if BASE not in line:
                continue
            t = json.loads(line)
            owner = t["name"]
            if owner != BASE and not any(b["name"] == BASE for b in t["bases"]):
                continue
            fields = [(m["name"], m["offset"]) for m in t["members"] if m["kind"] == "field"]
            bases = [(b["decl"], b["offset"]) for b in t["bases"]]
            require(t["size"] == 32 and bases == ([] if owner == BASE else [("public " + BASE, 0)])
                    and fields == ([("_vptr$IHistoricMomentDispatcher", 0), ("m_Handles", 8)]
                                   if owner == BASE else []), owner)
            methods[owner] = {m["name"]: m for m in t["members"]}
    slots = defaultdict(list)
    for row in read_tsv(tables):
        if row["owner"] in methods:
            slots[row["owner"]].append(row)
    records = {r["rva"]: r["implementation"]
               for r in read_tsv(ROOT / "docs/functions/history_lifetimes.tsv")}
    result = {}
    for owner, members in methods.items():
        name = owner.split("::")[-1]
        c, d = members[name], members["~" + name]
        rows = slots[owner]
        require(c["artificial"] and c["linkage"] == symbol(owner, "C2")
                and d["virtual"] and d["slot"] == 0 and members["Initialize"]["slot"] == 2, owner)
        if owner == BASE:
            require(d["rvas"] == [0x29ed790, 0x29eda10] and rows[2]["external"] == "__cxa_pure_virtual"
                    and members["Shutdown"]["slot"] == 3, owner)
            check_slots(rows, "0x29ed790", "0x29eda10")
        else:
            ctor, deleting = hex(c["rva"]), hex(d["rva"])
            check_slots(rows, "0x29ed790", deleting)
            for variant, address, size, method in (("C2", ctor, 25, name), ("D0", deleting, 18, "~" + name)):
                require(native.raw[address] == [(symbol(owner, variant), size)]
                        and records.pop(address) == owner + "::" + method, address)
            require(rows[2]["target"] == hex(members["Initialize"]["rva"]), owner)
            if "OnSignal" in members:
                require(members["OnSignal"]["slot"] == 4 and
                        rows[4]["target"] == hex(members["OnSignal"]["rva"]), owner)
            result[owner] = (ctor, deleting, len(rows))
        require(len(rows) == 4 + ("OnSignal" in members) and rows[3]["target"] == "0x29ed4f0"
                and [r["slot"] for r in rows] == [hex(8*i) for i in range(len(rows))], owner)
    require(len(result) == 39 and not records, "incomplete lifetime family")
    return result


def check_registry(native, owners, got):
    addresses = {s: a for a, names in native.symbols.items() for s in names if BASE in s}
    imports = {0x1f5ca10: symbol(BASE, "C2"), 0x1e5dd20: symbol(BASE, "D2"), 0x1e79f60: "_ZdlPv",
               0x1e72570: "_Znwm", 0x1e8bdc0: native.raw["0x29dbaa0"][0][0],
               0x1f986f0: native.raw["0x242f7d0"][0][0]}
    source = (ROOT / "src/GameCore/Game/History/Manager.cpp").read_text()
    order = re.findall(r"registry.push_back\(std::make_unique<(\w+)>\(\*this\)\);", source)
    startup = [hex(int(x, 16)) for x in re.findall(
        r"(?:call|jmp) (\w+) <__cxx_global_var_init\.\d+>", "\n".join(native.body("0x1fc5540")))]
    require(len(startup) == len(order) == 39 and {NS + n for n in order} == owners.keys(), "registry")
    for name, address in zip(order, startup):
        owner = NS + name
        auto = f"GameCore::AutoRegister<{BASE}, {owner}>::AutoRegister()"
        register = f"void {REGISTRY}::Register<{owner}>()"
        for transfer, target in ((native.body(address)[-1], auto),
                                 (native.body(addresses[auto])[0], register)):
            require(transfer.startswith("jmp ") and transfer.endswith(f"<{target}@plt>"), transfer)
            imports[int(transfer.split()[1], 16)] = native.raw[addresses[target]][0][0]
        body = native.body(addresses[register])
        require(body[3:12] == (f"call 1e8bdc0 <{REGISTRY}::GetTypes()@plt>", "mov r14,rax",
                "mov edi,0x20", "call 1e72570 <operator new(unsigned long)@plt>", "mov rbx,rax",
                "xorps xmm0,xmm0", "movaps XMMWORD PTR [rbx+0x10],xmm0",
                "movaps XMMWORD PTR [rbx],xmm0", "mov rdi,rbx")
                and body[12].endswith(f"<{owner}::{name}()@plt>")
                and body[13] == "mov QWORD PTR [rsp],rbx"
                and body[18:20] == ("mov QWORD PTR [rax],rcx", "add QWORD PTR [r14+0x8],0x8")
                and f"__emplace_back_slow_path<{owner}*>" in body[23], owner)
        imports[int(body[12].split()[1], 16)] = symbol(owner, "C2")
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
    # Process-wide vector guarded by __cxa_guard, registered for reverse destruction.
    get = "\n".join(native.body("0x29dbaa0"))
    require(got[native.raw["0x29df690"][0][0]] == 0x3b21020 and "# 3b21020 " in get
            and "__cxa_guard_acquire" in get and "__cxa_atexit" in get and "__cxa_guard_release" in get,
            "static registry ownership")
    for address, slot in (("0x29da220", "10"), ("0x29da470", "18"), ("0x29df690", "8")):
        body = native.body(address)
        i = body.index(f"call QWORD PTR [rax+0x{slot}]")
        require(body[i-1] == "mov rax,QWORD PTR [rdi]", address)
        if slot == "8":
            require(body[i-6:i-3] == ("mov rdi,QWORD PTR [rbx-0x8]", "mov QWORD PTR [rbx-0x8],0x0",
                                      "lea rbx,[rbx-0x8]"), address)
        else:
            require(body[i-2] == "mov rdi,QWORD PTR [rbx]" and body[i+1] == "add rbx,0x8"
                    and f"call 1e8bdc0 <{REGISTRY}::GetTypes()@plt>" in body[:i], address)


def check_base(native):
    for address, variant, size in (("0x29ee6a0", "C2", 30), ("0x29ed790", "D2", 23),
                                   ("0x29eda10", "D0", 2)):
        require(native.raw[address] == [(symbol(BASE, variant), size)], address)
    ctor, dtor = native.body("0x29ee6a0"), native.body("0x29ed790")
    require(ctor[1:3] == dtor[1:3] == ("add rax,0x10", "mov QWORD PTR [rdi],rax")
            and all("# 3b17410 " in b[0] for b in (ctor, dtor))
            and ctor[3:] == ("xorps xmm0,xmm0", "movups XMMWORD PTR [rdi+0x8],xmm0",
                             "mov QWORD PTR [rdi+0x18],0x0", "ret")
            and dtor[3] == "add rdi,0x8" and dtor[4].startswith("jmp 1f986f0 ")
            and native.body("0x29eda10") == ("ud2",), "base vector lifetime or trap")
    require(native.body("0x242f7d0")[16:21] == ("mov rdi,rbx",
            "call 1fb9748 <GameCore::Message::Handle::~Handle()@plt>", "add rbx,0xfffffffffffffff0",
            "add r12,0x10", "jne 242f800"), "reverse handle cleanup")
    require(native.body("0x29ed4f0")[8:13] == ("mov rdi,rbx",
            "call 1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>", "add rbx,0x10",
            "cmp r14,rbx", "jne 29ed510"), "forward shutdown")


# Eight host dispatchers cache rule indices captured at registration. Check the
# extra stores between the vptr write and epilogue separately from native C2.
ZERO = "0f57c00f114340"
EXTRA = {
    "BuildingConstructedMomentDispatcher": ZERO + "0f114350",
    "DistrictConstructedMomentDispatcher": ZERO + "0f114350",
    "ImprovementConstructedMomentDispatcher": ZERO + "0f114350",
    "ProjectCompletedMomentDispatcher": ZERO + "48c7435000000000",
    "GovernmentEnactedMomentDispatcher": ZERO,
    "CombatOccurredMomentDispatcher": "660f76c0f30f7f434048c74350ffffffff",
    "RouteChangedDispatched": "c74340ffffffff",
    "UnitPromotedMomentDispatcher": "c74340ffffffff",
}


def check_object(native, owners, got, path):
    dump = objdump(path, "-rt")
    tables = {s: (int(addr, 16), int(size, 16)) for addr, size, s in re.findall(
        r"^(\w+)\s+g\s+O .data.rel.ro\s+(\w+) (_ZTV\w+)$", dump, re.M)}
    relocs = {}
    for section in dump.split("RELOCATION RECORDS FOR [")[1:]:
        key, _, body = section.partition("]:")
        relocs[key] = {int(i, 16): (kind, name) for i, kind, name in re.findall(
            r"^(\w+) (R_\w+)\s+(\S+)$", body, re.M)}
    code = {}
    for section in objdump(path, "-s").split("Contents of section ")[1:]:
        key, _, body = section.partition(":\n")
        if key.startswith(".text._ZN8GameCore4Game7History"):
            code[key] = bytes.fromhex("".join(line[6:42] for line in body.splitlines()))
    base = symbol(BASE, "C2")[:-4]
    with native.image.open("rb") as image:
        for owner, (ctor, deleting, count) in owners.items():
            prefix = symbol(owner, "C2")[:-4]
            table = "_ZTV" + prefix[2:] + "E"
            addr, size = tables[table]
            slots = [relocs[".data.rel.ro"][addr + 16 + 8*i][1] for i in range(count)]
            require(size == (count+2)*8 and slots[:4] == [symbol(BASE, "D2"), symbol(owner, "D0"),
                    prefix + "10InitializeEv", base + "8ShutdownEv"], owner)
            if count == 5:
                require(slots[4].startswith("_ZNK" + prefix[3:] + "8OnSignalE"), owner)
            for rva, entry, calls in (
                (ctor, prefix + "CI2NS1_25IHistoricMomentDispatcherEERNS1_7ManagerE", {
                    5: ("PLT32", base + "C2ERNS1_7ManagerE", 0x1f5ca10),
                    12: ("REX_GOTPCRELX", table, got[table])}),
                (deleting, symbol(owner, "D0"), {5: ("PLT32", symbol(BASE, "D2"), 0x1e5dd20),
                                                14: ("PLT32", "_ZdlPv", 0x1e79f60)})):
                key = ".text." + entry
                require(relocs[key] == {i: ("R_X86_64_" + kind, name + "-0x0000000000000004")
                                        for i, (kind, name, _) in calls.items()}, rva)
                raw = bytearray(code[key])
                pc = int(rva, 16)
                for i, (_, _, target) in calls.items():
                    require(raw[i:i+4] == bytes(4), rva)
                    raw[i:i+4] = (target - pc - i - 4).to_bytes(4, "little", signed=True)
                if rva == ctor:
                    require(raw[23:-2] == bytes.fromhex(EXTRA.get(owner.split("::")[-1], "")), owner)
                    del raw[23:-2]
                image.seek(pc)
                require(raw == image.read(native.raw[rva][0][1]), rva)


def verify():
    native = Native()
    owners = check_types(native)
    got = {s: int(addr, 16) for addr, s in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\w+)$", objdump(native.image, "-R"), re.M)}
    check_base(native)
    check_registry(native, owners, got)
    source = "".join(f'#include "src/GameCore/Game/History/{module}.cpp"\n' for module in MODULES)
    with TemporaryDirectory(dir=ROOT / "target") as tmp:
        path = Path(tmp) / "history.o"
        subprocess.run(["clang++-18", "-std=c++20", "-O2", "-fPIC", "-fno-inline", "-ffunction-sections",
                        "-fno-sized-deallocation", "-Wno-inconsistent-missing-override", *eastl_flags(),
                        "-I", ROOT / "include", "-I", ROOT, "-x", "c++", "-c", "-o", path, "-"],
                       input=source, text=True, check=True)
        check_object(native, owners, got, path)
    print("39 registered dispatcher C2/D0 pairs, virtual slots, shutdown and reverse deletion passed.")


if __name__ == "__main__":
    verify()
