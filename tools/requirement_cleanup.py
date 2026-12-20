"""Compare requirement teardown against XP2 slots, member calls and Clang output.

C6_BUILD points at the configured CMake directory for EASTL include flags.
Only the translation units defining the relevant vtables are compiled.
"""
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from handler_assembly import DELETE, SLOTS, check_plt, check_slots, symbol
from inventory import ROOT, digest, require
from requirement_lifetimes import member_calls, vtable
from row_lifetimes import TYPES
from special_members import Native, compile_probe, eastl_flags, objdump, relocated_body

PREFIX = "GameEffects::Requirements::"
HOST = "Simulation::Requirements::"
UNSUBSCRIBE, HANDLE = "1f63960", "1fb9748"
# Explicit unsubscribe order, by DWARF field index, when different from declaration order.
ORDER = {"AllianceSharesSecretSociety": [1, 0], "PlayerIsSuzerain": [0, 2, 1, 3],
         "PlotImprovementTypeMatches": [1, 2, 3, 4, 0],
         "PlayerIsSuzerainOfX": [0], "PlayerIsSuzerainXType": [0]}
REGISTRY = {
    "GameEffects::SimpleRequirementDefinition": ("0x2430c80", "0x2430cb0"),
    "GameEffects::SimpleRequirementSetDefinition": ("0x2430cd0", "0x2430d00"),
    "GameEffects::RequirementLibrary": ("0x241dd80", "0x2438de0"),
}


def complete_body(native, address, t, imports):
    name = t["short_name"]
    body = native.body(address)
    fields = [(f["type"], f["offset"]) for f in t["members"] if "offset" in f]
    handles = [offset for ty, offset in fields if ty == "GameCore::Message::Handle"]
    base = t["bases"][0]["name"]
    if base.endswith("::AdjacentPlotRequirement"):
        base = PREFIX + "PlotRequirement"
    calls = list(member_calls(body))
    tail, offset = calls.pop()
    require(offset == 0 and any(l.startswith(f"jmp {tail} <{base}::~") for l in body), address)
    imports[int(tail, 16)] = symbol(base, "D2")
    if name == "RequirementSetIsMet":
        require(body[8:17] == ("mov rdi,QWORD PTR [rbx+0x88]", "test rdi,rdi", "je 23913de",
            "mov rax,QWORD PTR [rdi]", "call QWORD PTR [rax+0x78]", "mov rcx,QWORD PTR [rax]",
            "lea rsi,[rbx+0x98]", "mov rdi,rax", "call QWORD PTR [rcx]") and
            calls[2:] == [(HANDLE, 152), ("1eca9b0", 136)], address)
        return
    order = ORDER.get(name, range(len(handles)))
    expected = [(UNSUBSCRIBE, handles[i]) for i in order]
    for ty, offset in reversed(fields):
        if ty == "GameCore::Message::Handle":
            expected.append((HANDLE, offset))
        elif ty == "std::__1::string":
            expected.append(("1f26280", offset))
        elif ty.startswith("std::__1::vector<bool"):
            expected.append(("1eba290", offset))
        elif ty.startswith("Types::Vector<GameCore::ResourceTypes"):
            expected.append(("1fb89d0", offset))
    require(calls == expected, f"{name}: {calls} != {expected}")



def check_registry(native, slots, types):
    """Verify native member receivers and compare Clang's emitted vtables and transfers."""
    records = {r["rva"]: r["implementation"].split("::~")[0]
               for r in read_tsv(ROOT / "docs/functions/requirement_registry_cleanup.tsv")}
    system = "GameEffects::RequirementSystem"
    owners = {owner: records[complete] for owner, (complete, _) in REGISTRY.items()}
    source = ''.join(f'#include "{ROOT}/src/{name}.cpp"\n'
                     for name in ("GameEffects/RequirementSystem", "GameEffects/RequirementLibrary",
                                  "GameEffects/Requirements/SimpleRequirement"))
    source += f'static_assert(!std::is_polymorphic_v<{system}>);\n'
    source += f'extern "C" void finish({system}* p) {{ p->~RequirementSystem(); }}\n'
    for owner, target in owners.items():
        parent = owner.replace("::Simple", "::I")
        if owner == parent:
            require(not types[owner]["bases"], owner)
        else:
            base, = types[owner]["bases"]
            require(base["name"] == parent and base["offset"] == 0 and base["access"] == "public", owner)
        name = parent.split("::")[-1]
        require(owner == target, owner)
        source += f"static_assert(std::is_convertible_v<{target}*, {parent}*>);\n"
        source += f'extern "C" void drop_{name}({parent}* p) {{ delete p; }}\n'
        source += f'extern "C" void end_{name}({parent}* p) {{ p->~{name}(); }}\n'

    tables = {}

    def inspect(path):
        for block in objdump(path, "-r").split("RELOCATION RECORDS FOR [.data.rel.ro.")[1:]:
            key, _, text = block.partition("]:\n")
            tables[key] = {int(offset, 16): name for offset, name in
                           re.findall(r"^(\w+) R_X86_64_64\s+(\w+)", text, re.M)}

    code = compile_probe(source, ROOT / "include", compiler="clang++-18",
                         flags=("-fPIC", "-fno-inline", "-fdata-sections", "-Wno-inconsistent-missing-override"),
                         inspect_object=inspect)

    def transfers(target):
        return [line.split("PLT32 ")[1].split("-0x4")[0] for _, line in code[symbol(target, "D2")]
                if "PLT32 " in line]

    require(relocated_body(code["finish"], {symbol(records["0x2337dd0"], "D1"): 5})
            == b"\xe9" + bytes(4), system)
    calls = transfers(records["0x2337dd0"])
    require("TrimWeakList" in calls[0] and "SimpleRequirementSet" in calls[0] and
            "TrimWeakList" in calls[1] and "IRequirementE" in calls[1] and
            calls[2] == symbol(owners["GameEffects::RequirementLibrary"], "D1"), system)
    require([c.split("I", 1)[0] for c in calls[3:7]] == ["_ZNSt3map"] * 2 + ["_ZNSt8multimap"] * 2,
            "simulator callback bindings")
    teardown = [call for call in calls[7:] if "terminate" not in call]
    require(len(teardown) == 5 and all(k in call for k, call in zip(
        ["TemporaryRequirements", "SimpleRequirementSet", "weak_ptr",
         "SimpleRequirementSetDefinition", "SimpleRequirementDefinition"], teardown)), system)
    native_calls = list(member_calls(native.body("0x2337dd0")))
    require(native_calls == list(zip(
        "1f7c710 1ea2ca0 1faa7a0 1f8ebb0 1e6acd0 1e8ce40 1f16730 1e15a80".split(),
        [184, 160, 232, 208, 184, 160, 88, 16])), system)
    fields = [m for m in types[system]["members"] if m["kind"] == "field"]
    require(not types[system]["bases"] and fields[-1]["type"] == "GameEffects::RequirementLibrary" and
            [m["offset"] for m in fields[2:]] == [16, 88, 160, 184, 208, 232], system)

    with native.image.open("rb") as image:
        for owner, target in owners.items():
            complete, deleting = REGISTRY[owner]
            name = owner.split("::")[-1].replace("Simple", "I")
            for prefix, expected in (("drop", "4885ff7406488b07ff6008c3"), ("end", "488b07ff20")):
                require(relocated_body(code[prefix + "_" + name], {}) == bytes.fromhex(expected), owner)
            table = tables[vtable(target)]
            require(table[16] in (symbol(target, "D1"), symbol(target, "D2")) and
                    table[24] == symbol(target, "D0") and len(table) == len(slots[owner]) + 1, owner)
            for row in slots[owner][2:]:
                method = native.symbols[row["target"]][0].split("(")[0].split("::")[-1]
                require(method in table[16 + int(row["slot"], 16)], row["target"])
            pc = int(deleting, 16)
            image.seek(pc)
            plt = int(native.body(deleting)[2].split()[1], 16)
            require(relocated_body(code[table[24]], {table[16]: plt - pc, "_ZdlPv": DELETE - pc})
                    == image.read(18), deleting)
            members = [m for m in types[owner]["members"] if m["kind"] == "field" and not m.get("artificial")]
            calls = [c for c in transfers(target) if c.endswith("D2Ev")]
            if owner.endswith("Library"):
                offsets = [m["offset"] for m in reversed(members)]
                require(offsets == [80, 56, 32, 8] and len(calls) == 4 and
                        "unique_ptrIN11GameEffects22IRequirementSetFactory" in calls[0] and
                        "unique_ptrIN11GameEffects19IRequirementFactory" in calls[1] and
                        calls[2] == calls[3] == "_ZNSt6vectorIjSaIjEED2Ev", owner)
                imports = ["1f8ce20", "1f06ed0", "1ecc800", "1ecc800"]
            else:
                offsets = [members[2]["offset"], members[0]["offset"], 0]
                group = "SetDefinition" in owner
                require(offsets == [40, 8, 0] and len(calls) == 3 and
                        ("basic_string" if group else "ArgumentDefinition") in calls[0] and
                        "basic_string" in calls[1] and calls[2] == symbol("GameEffects::" + name, "D2"), owner)
                imports = ["1f6aa00", "1f26280", "1e8a430"] if group else ["1ec2d40", "1f26280", "1f56460"]
            require(list(member_calls(native.body(complete))) == list(zip(imports, offsets)), owner)


def check_native(targets):
    native = Native()
    types_file = native.folder / "types.jsonl"
    slot_file = native.folder.parent / "graph/slots.tsv"
    require(digest(types_file) == TYPES and digest(slot_file) == SLOTS, "wrong XP2 indexes")
    methods = {r["rva"]: r for r in read_tsv(native.folder / "methods.tsv") if r["rva"] in targets}
    slots = {r["owner"]: [] for r in methods.values()} | {name: [] for name in REGISTRY}
    require(len(targets) == len(methods) == 453 and len(slots) == 270, "incomplete inventory")
    types = {}
    with types_file.open() as stream:
        for line in stream:
            if "Requirement" in line and (t := json.loads(line))["name"] in (*slots, "GameEffects::RequirementSystem"):
                types[t["name"]] = t
    for row in read_tsv(slot_file):
        if row["owner"] in slots:
            slots[row["owner"]].append(row)
    imports = {DELETE: "_ZdlPv", int(UNSUBSCRIBE, 16): "_ZN8GameCore7Message6Handle11UnsubscribeEv"}
    result = {}
    with native.image.open("rb") as image:
        for owner, rows in slots.items():
            complete, deleting = (r["target"] for r in rows[:2])
            check_slots(rows, complete, deleting)
            if owner in REGISTRY:
                require(REGISTRY[owner] == (complete, deleting), owner)
            else:
                t = types[owner]
                parent, = t["bases"]
                require(parent["access"] == "public" and parent["offset"] == 0, owner)
                for a in (deleting, complete):
                    if a in targets and methods[a]["owner"] == owner:
                        require(methods[a]["declaration"] == f"virtual ~{t['short_name']}();" and
                                targets[a] == targets[deleting], a)
                if complete in targets and methods[complete]["owner"] == owner:
                    complete_body(native, complete, t, imports)
            if owner in REGISTRY or methods.get(complete, {}).get("owner") == owner:
                require(symbol(owner, "D2") in dict(native.raw[complete]), complete)
            pc = int(deleting, 16)
            image.seek(pc)
            if native.body(deleting) == ("ud2",):
                require(any(r["external"] == "__cxa_pure_virtual" for r in rows), owner)
                result[owner] = (targets[deleting], image.read(2), {})
                continue
            require(native.raw[deleting] == [(symbol(owner, "D0"), 18)], deleting)
            call = native.body(deleting)[2]
            plt = int(call.split()[1], 16)
            dest = call.split("<")[1].split("::~")[0]
            require(symbol(dest, "D2") in dict(native.raw[complete]), deleting)
            imports[plt] = symbol(dest, "D2")
            if owner in REGISTRY:
                require(native.body(deleting)[3:] == ("mov rdi,rbx", "pop rbx",
                        "jmp 1e79f60 <operator delete(void*)@plt>"), deleting)
            else:
                result[owner] = (targets[deleting], image.read(18), {"_ZdlPv": DELETE - pc, "complete": plt - pc})
        check_plt(native, image, imports)
    require(native.body("0x23362c0") == ("ret",), "library initialization")
    trim = native.body("0x2337dd0")
    require([l.split()[1] for l in trim if l.startswith("call ")][:8] ==
            "1f7c710 1ea2ca0 1faa7a0 1f8ebb0 1e6acd0 1e8ce40 1f16730 1faa7a0".split()
            and trim[5] == trim[9] == "mov esi,0x1", "system release order")
    check_registry(native, slots, types)
    return result


def modules(targets):
    homes = {r["module"] for r in read_tsv(ROOT / "docs/scaffold_inventory.tsv") if r["rva"] in targets}
    # Several generated files contain only metadata. Their key functions live
    # with the gameplay implementation and emit the vtable there.
    metadata = {
        "CityHasAnyWonder", "CityHasResourceTypeImproved",
        "PlayerDistrictThreshold", "PlayerEraAtLeast",
        "PlayerHasImprovement", "PlayerIsSuzerainOfX",
        "PlotAdjacentTerrainTypeMatches", "PlotAnyAdjacentResource", "PlotImprovementTagMatches",
        "PlotNearCapital", "PlotWonderEra",
    }
    sources = homes - {"GameEffects/Requirements/" + name for name in metadata}
    sources.add("GameEffects/Objects/EffectOwners")
    return homes, sources


def compile_objects(folder, sources):
    for module in sorted(sources):
        path = folder / (module.replace("/", "_") + ".o")
        subprocess.run(["clang++-18", "-std=c++20", "-O1", "-DNDEBUG", "-fno-fast-math",
                        "-ffp-contract=off", "-fPIC", "-ffunction-sections", "-fdata-sections",
                        "-fno-inline", "-Wno-inconsistent-missing-override", "-I", ROOT / "include",
                        "-I", ROOT / "src", *eastl_flags(), "-c", ROOT / f"src/{module}.cpp", "-o", path],
                       check=True)


def check_objects(folder, sources, inventory):
    tables = {vtable(target): owner for owner, (target, _, _) in inventory.items()}
    seen = {}
    transfers = {}
    for module in sorted(sources):
        path = folder / (module.replace("/", "_") + ".o")
        relocs = objdump(path, "-r")
        for block in relocs.split("RELOCATION RECORDS FOR [.text.")[1:]:
            key = block.partition("]:")[0]
            if key.endswith("D2Ev") and key.startswith(("_ZN10Simulation", "_ZN11GameEffects")):
                calls = re.findall(r"R_X86_64_PLT32\s+(\w+)", block.partition("\n\n")[0])
                require(transfers.setdefault(key, calls) == calls, key)
        functions = {}
        for block in relocs.split("RELOCATION RECORDS FOR [.data.rel.ro.")[1:]:
            key = block.partition("]:")[0]
            if key not in tables:
                continue
            owner = tables[key]
            target, original, imports = inventory[owner]
            lines = block.split("\n\n")[0].splitlines()
            complete, deleting = [l.split()[-1] for l in lines[3:5]]
            require(lines[3].startswith("0000000000000010 R_X86_64_64") and
                    lines[4].startswith("0000000000000018 R_X86_64_64") and
                    deleting == symbol(target, "D0") and complete.endswith(("D1Ev", "D2Ev")), owner)
            functions[deleting] = (owner, complete, original, imports)
            require(owner not in seen, owner)
            seen[owner] = complete
        require(functions, module)
        dump = objdump(path, "-drw", "-Mintel", *("-j.text." + k for k in functions))
        for name, (owner, complete, original, imports) in functions.items():
            body = dump.split(f"Disassembly of section .text.{name}:\n")[1].lstrip().split("\n\n")[0]
            code = []
            for line in body.splitlines()[1:]:
                _, data, insn = line.split("\t", 2)
                code.append((bytes.fromhex(data), " ".join(insn.split())))
            mapping = {complete if k == "complete" else k: v for k, v in imports.items()}
            require(relocated_body(code, mapping) == original, owner)
    require(seen.keys() == inventory.keys(), f"missing host vtables: {inventory.keys()-seen.keys()}")
    check_cleanup_paths(seen, transfers)


def check_cleanup_paths(seen, transfers):
    # Clang may merge an implicit D1 with a base D2. Walk the actual emitted
    # transfers, stopping at the independently checked requirement bases.
    def trace(entry, path=()):
        entry = entry.removesuffix("D1Ev") + "D2Ev" if entry.endswith("D1Ev") else entry
        require(entry not in path, entry)
        yield entry
        for callee in transfers.get(entry, ()):
            if callee.endswith(("D1Ev", "D2Ev")):
                yield from trace(callee, (*path, entry))
            else:
                yield callee

    # These requirements own native message handles instead of signal closures.
    handle_owners = {PREFIX + name for name in (
        "PlayerHasGivenInfluenceTokens", "PlayerIsAtPeace", "PlayerIsSuzerain", "PlayerIsSuzerainBonusEnabled",
        "AllianceSharesSecretSociety", "PlayerHasMostWMDCityHits", "PlayerIsDifferentSecretSociety",
        "PlayerIsSameSecretSociety", "PlayerHasAtLeastNumMilitaryUnits", "PlayerNukeLover",
        "TeamHasMostWMDCityHits", "PlotAdjacentTerrainTypeMatches", "PlotImprovementTagMatches", "PlotHasFallout")}
    roots = {symbol(PREFIX + name, "D2") for name in ("SimpleRequirement", "ConstRequirement")}
    for owner, complete in seen.items():
        calls = list(trace(complete))
        require(roots.intersection(calls), f"{owner}: missing base teardown")
        if owner == "GameEffects::Requirements::RequirementSetIsMet":
            disconnect = calls.index("_ZN8GameCore7Message6Handle11UnsubscribeEv")
            release = next(i for i, call in enumerate(calls) if "SimpleRequirementSet" in call)
            require(disconnect < release, owner)
        if owner in handle_owners:
            handles = calls.count("_ZN8GameCore7Message6HandleD2Ev")
            require(handles and calls[1:1+handles] ==
                    ["_ZN8GameCore7Message6Handle11UnsubscribeEv"] * handles, owner)
        for base, release in (("PlayerRequirement", "10DisconnectEv"), ("CityRequirement", "11UnsubscribeEv"),
                              ("PlotSubscriptions", "5ClearEv")):
            entry = symbol(HOST + base, "D2")
            if entry in calls:
                require(calls[calls.index(entry)+1] == entry[:-4] + release, owner)


def callers(homes, inventory):
    source = "".join(f'#include "{m}.hpp"\n' for m in sorted(homes))
    for owner, (target, _, _) in inventory.items():
        require(owner == target, owner)
        source += f"static_assert(std::is_convertible_v<{target}*, GameEffects::IRequirement*>);\n"
    for name in ("SimpleRequirement", "ConstRequirement", "PlotRequirement",
                 "AdjacentPlotRequirement", "AttackerPlotRequirement"):
        source += f'extern "C" void end_{name}({PREFIX}{name}* p) {{ p->~{name}(); }}\n'
        source += f'extern "C" void drop_{name}({PREFIX}{name}* p) {{ delete p; }}\n'
    code = compile_probe(source, ROOT / "include", compiler="clang++-18",
                         flags=("-fPIC", "-fno-inline", "-Wno-inconsistent-missing-override"))
    require(len([s for s in code if s.startswith(("end_", "drop_"))]) == 10, "missing caller")
    for name, body in code.items():
        if name.startswith(("end_", "drop_")):
            expected = "488b07ff20" if name.startswith("end_") else "4885ff7406488b07ff6008c3"
            require(relocated_body(body, {}) == bytes.fromhex(expected), name)


def check():
    targets = {r["rva"]: r["implementation"].split("::~")[0]
               for r in read_tsv(ROOT / "docs/functions/requirement_cleanup.tsv")}
    homes, sources = modules(targets)
    inventory = check_native(targets)
    callers(homes, inventory)
    with TemporaryDirectory(dir=ROOT / "target") as tmp:
        compile_objects(Path(tmp), sources)
        check_objects(Path(tmp), sources, inventory)
    print(f"Verified {len(targets)} requirement addresses on {len(inventory)} classes and registry boundaries")


if __name__ == "__main__":
    check()
