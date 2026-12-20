"""Check adjacent plot requirements against XP2 and the emitted host ABI."""
import json
import re

from class_assembly import read_tsv
from handler_assembly import DELETE, SLOTS, check_plt, check_slots, symbol
from inventory import ROOT, digest, require
from requirement_lifetimes import constructor, member_calls, vtable
from row_lifetimes import TYPES
from special_members import Native, compile_probe, objdump, relocated_body

BASE = "AdjacentPlotRequirement"
PLOT = "GameEffects::Requirements::PlotRequirement"
PREFIX = "GameEffects::Requirements::"
ARGUMENTS = "RN10Simulation12Requirements14PlotConditionsE"
# allocate_shared callers for the four leaves with no additional members.
FACTORIES = {
    "PlotAdjacentToCoast": "0x253d200",
    "PlotAdjacentToLake": "0x253d9e0",
    "PlotAdjacentToMountain": "0x253e1d0",
    "PlotAdjacentToNaturalWonder": "0x253e9c0",
}


def compile_lifetimes(owners):
    # Compile only the real special members. Keep D1/D2 aliases visible.
    text = (ROOT / "src/GameEffects/Requirements/Plot.cpp").read_text()
    source = '#include "GameEffects/Requirements/Plot.hpp"\nnamespace GameEffects::Requirements {\n'
    for owner in owners:
        name = owner.split("::")[-1]
        require(owner == PREFIX + name, owner)
        source += f"static_assert(std::is_convertible_v<{name}*, PlotRequirement*>);\n"
        members = re.findall(rf"^{name}::~?{name}\(.*?(?: = default;|{{}}|^}})$", text, re.M | re.S)
        require(len(members) == 2, name)
        source += "\n".join(members) + "\n"
        if name in FACTORIES:
            source += f'static_assert(sizeof({name}) == sizeof({BASE}));\n'
            source += (f'extern "C" void init_{name}({name}* p, Simulation::Requirements::PlotConditions& d) '
                       f'{{ new (p) {name}(d); }}\n')
    source += """
    extern "C" void end(AdjacentPlotRequirement* p) { p->~AdjacentPlotRequirement(); }
    extern "C" void drop(AdjacentPlotRequirement* p) { delete p; }
    }"""

    def inspect(path):
        dump = objdump(path, "-r")
        for owner in owners:
            target = PREFIX + owner.split("::")[-1]
            table = dump.split(f"RELOCATION RECORDS FOR [.data.rel.ro.{vtable(target)}]:\n")
            require(len(table) == 2, target)
            entries = table[1].split("\n\n")[0].splitlines()
            for offset, variant in ((16, "D1"), (24, "D0")):
                require(entries[offset // 8].split() == [
                    f"{offset:016x}", "R_X86_64_64", symbol(target, variant)], target)

    code = compile_probe(source, ROOT / "include", compiler="clang++-18", inspect_object=inspect,
                         flags=("-fPIC", "-fdata-sections", "-fno-inline", "-Wno-inconsistent-missing-override"))
    require(relocated_body(code["end"], {}) == bytes.fromhex("488b07ff20"), "complete dispatch")
    require(relocated_body(code["drop"], {}) == bytes.fromhex("4885ff7406488b07ff6008c3"), "delete dispatch")
    return code


def check_factory(native, owner, name, imports):
    body = native.body(FACTORIES[name])
    ctor = f"<{owner}::{name}()@plt>"
    site, = [i for i, line in enumerate(body) if line.endswith(ctor)]
    require(body[site - 13:site] == (
        "xorps xmm0,xmm0",
        *(f"movups XMMWORD PTR [rbx+{hex(i)}],xmm0" for i in range(0xa8, 0x17, -16)),
        "mov QWORD PTR [rbx+0xb8],0x0", "mov rdi,r15"), name)
    imports[int(body[site].split()[1], 16)] = symbol(owner, "C2")


def check():
    native = Native()
    records = {r["rva"]: r["implementation"] for r in read_tsv(
        ROOT / "docs/functions/plot_requirement_lifetimes.tsv")}
    methods = {r["rva"]: r for r in read_tsv(native.folder / "methods.tsv") if r["rva"] in records}
    slots = {r["owner"]: [] for r in methods.values()}
    require(len(records) == 22 and len(slots) == 11, "incomplete adjacent plot inventory")
    types_file = native.folder / "types.jsonl"
    slot_file = native.folder.parent / "graph/slots.tsv"
    require(digest(types_file) == TYPES and digest(slot_file) == SLOTS, "wrong XP2 indexes")
    types = {}
    with types_file.open() as stream:
        for line in stream:
            if "GameEffects::Requirements::" in line:
                t = json.loads(line)
                if t["name"] in slots:
                    types[t["name"]] = t
    for row in read_tsv(slot_file):
        if row["owner"] in slots:
            slots[row["owner"]].append(row)
    got = {name: int(addr, 16) for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    code = compile_lifetimes(slots)
    imports = {DELETE: "_ZdlPv", 0x1fa4eb0: symbol(PLOT, "D2"), 0x1e05bb0: symbol(PLOT, "C2"),
               0x1e55470: symbol("GameEffects::Requirements::" + BASE, "C2")}
    # The simulator destroys its nonvirtual bindings and then transfers the
    # original this pointer to PlotRequirement. XP2 has no bindings subobject.
    base_cleanup = code[symbol(PREFIX + BASE, "D2")]
    require(relocated_body(base_cleanup, {symbol("Simulation::Requirements::PlotBindings", "D2"): 16,
                                          symbol("GameEffects::Requirements::PlotRequirement", "D2"): 25})
            == bytes.fromhex("534889fb4881c718010000e8000000004889df5be900000000"), BASE)
    with native.image.open("rb") as image:
        for address, impl in records.items():
            owner = methods[address]["owner"]
            name = types[owner]["short_name"]
            target, method = impl.rsplit("::", 1)
            require(target == PREFIX + name and method.lstrip("~") == name, address)
            parent, = types[owner]["bases"]
            base = PLOT if name == BASE else "GameEffects::Requirements::" + BASE
            require(parent["offset"] == 0 and parent["decl"] == "public " + base, address)
            pc = int(address, 16)
            image.seek(pc)
            if method == name:
                require(native.raw[address] == [(symbol(owner, "C2"), 25)], address)
                if name == BASE:
                    # The host zeroes the range here, XP2 in the shared allocation.
                    body = code[symbol(target, "C2")[:-1] + ARGUMENTS]
                    fields = [(m["name"], m["offset"]) for m in types[owner]["members"]
                              if m.get("type") == "uint8_t"]
                    require(fields == [("m_MinRange", 160), ("m_MaxRange", 161)] and
                            "call 1e05bb0 " in native.body(address)[2] and
                            f"# {got[vtable(owner)]:x} " in native.body(address)[3] and
                            "PlotRequirementC2EN10Simulation6Appeal11PlotQueriesE" in body[12][1] and
                            vtable(target) in body[18][1] and
                            body[21][1] == "mov WORD PTR [rbx+0x178],0x0", address)
                    continue
                require(types[owner]["size"] == 168 and types[base]["size"] == 168, address)
                check_factory(native, owner, name, imports)
                original = image.read(25)
                for variant in ("C1", "C2"):
                    entry = symbol(target, variant)[:-1] + ARGUMENTS
                    require(constructor(code[entry], target, PREFIX + BASE, pc, 0x1e55470,
                                        got[vtable(owner)], arguments=ARGUMENTS) == original, address)
                entry = symbol(target, "C1")[:-1] + ARGUMENTS
                require(relocated_body(code["init_" + name], {entry: 5}) == b"\xe9" + bytes(4), address)
                continue

            entries = {sym: addr for addr, row in methods.items() if row["owner"] == owner
                       for sym, _ in native.raw[addr]}
            complete = "0x23f8b20" if name == BASE or name in FACTORIES else entries[symbol(owner, "D2")]
            deleting = entries[symbol(owner, "D0")]
            check_slots(slots[owner], complete, deleting)
            require(code[symbol(target, "D1")] == code[symbol(target, "D2")], address)
            if name == BASE or name in FACTORIES:
                require(code[symbol(target, "D1")] == base_cleanup, address)
            elif address == complete:
                # Compare each receiver, including reverse member destruction.
                handles = [m["offset"] for m in types[owner]["members"]
                           if m.get("type") == "GameCore::Message::Handle"]
                strings = [m["offset"] for m in types[owner]["members"] if m.get("type") == "std::__1::string"]
                offsets = handles + strings + handles[::-1]
                native_calls = ["1f63960"] * len(handles) + ["1f26280"] * len(strings) + ["1fb9748"] * len(handles)
                require(list(member_calls(native.body(address))) ==
                        list(zip(native_calls, offsets)) + [("1fa4eb0", 0)], address)
                body = [ins for _, ins in code[symbol(target, "D2")]]
                calls = [ins.split("PLT32 ")[1].split("-0x4")[0] for ins in body if "PLT32 " in ins]
                expected = (["Handle11UnsubscribeEv"] * len(handles) + ["basic_string"] * len(strings)
                            + ["HandleD1Ev"] * len(handles) + [symbol(PREFIX + BASE, "D2")])
                receivers = [offset for _, offset in member_calls(body)]
                shift = receivers[0] - handles[0]  # PlotBindings and host base layout
                require(receivers == [x + shift for x in offsets] + [0] and
                        all(part in call for part, call in zip(expected, calls[:len(expected)], strict=True)), address)
                continue
            require(address == deleting, address)
            body = code[symbol(target, "D0")]
            if name == BASE:
                require(native.raw[address] == [(symbol(owner, "D0"), 2)] and
                        slots[owner][-1]["external"] == "__cxa_pure_virtual" and
                        relocated_body(body, {}) == image.read(2) == b"\x0f\x0b", address)
                continue
            plt = int(native.body(address)[2].split()[1], 16)
            expected = PLOT if name in FACTORIES else owner
            require(symbol(expected, "D2") in dict(native.raw[complete]), address)
            imports[plt] = symbol(expected, "D2")
            require(native.raw[address] == [(symbol(owner, "D0"), 18)] and
                    relocated_body(body, {symbol(target, "D1"): plt - pc, "_ZdlPv": DELETE - pc})
                    == image.read(18), address)
        check_plt(native, image, imports)
    print(f"Verified {len(records)} adjacent plot lifetime records including six ordered handle teardowns")


if __name__ == "__main__":
    check()
