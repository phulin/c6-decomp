"""Compare implicit effect cleanup and typed delete callers with Linux XP2."""
from collections import defaultdict
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from effect_interface_assembly import functions
from handler_assembly import DELETE, SLOTS, check_plt, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, eastl_flags, objdump

NS = "GameEffects::Effects::"
SAVE = ("push rbx", "mov rbx,rdi")
RESTORE = ("mov rdi,rbx", "pop rbx")
GRANT = "GrantPlayerSpecificTechBoostGreatPerson"
TRACKED = "TooltippedTrackedValue"
BASE = "BaseEffect"
# First and second element type, then second vector offset in the XP2 layout.
UNIT_PRODUCTION = "AdjustUnitProduction"
UNIT_COPIES = {"AdjustExtraUnitCopy", "AdjustExtraUnitCopyTag"}
SLOTS_EFFECT = "AdjustGovernmentSlots"
TRADE_EFFECT = "AdjustPlayerInternationalTradeRouteYieldModifier"
EFFECT_VECTORS = {
    SLOTS_EFFECT: ("GovernmentSlotTypes", "int", 40),
    TRADE_EFFECT: ("YieldTypes", "FixedPointT<8>", 32),
    UNIT_PRODUCTION: ("UnitTypes", "int", 32),
    "AdjustCityYieldChange": ("YieldTypes", "int", 32),
    "AdjustCityYieldModifier": ("YieldTypes", "int", 32),
    "AdjustBuildingProduction": ("BuildingTypes", "DistrictTypes", 40),
    "AdjustUnitPurchaseCost": ("UnitTypes", "int", 32),
}
DIPLO = "DiplomacyBaseEffect"
SIMPLE = "DiplomacySimpleEffect"
COMBAT = {"AdjustPlayerStrengthModifier", "AdjustUnitCombatUnitCapture", "AdjustUnitStrengthFromCulturalIdentity"}


# Native and host field names in destruction order. All three strings have
# the same destructor, so checking the callee alone cannot identify them.
STRINGS = (("m_SimpleModifierDescription", "description"),
           ("m_StatementKey", "statement_key"), ("m_DiplomacyKey", "diplomacy_key"))


def fields(layout):
    for field in reversed(layout["members"]):
        if "offset" not in field:
            continue
        t = field["type"].removeprefix("const ")
        if t == "GameEffects::ModifierObjectReference":
            kind = "shared_ptr"
        elif t in ("GameEffects::ArgumentString", "GameEffects::ModifierId", "std::__1::string"):
            kind = "basic_string"
        elif t in ("GameCore::LocalizationString", "String::Basic"):
            kind = "BasicT"
        elif t.startswith("Types::Vector<"):
            kind = "Vector"
        elif t.startswith("std::__1::vector<") or t == "GameEffects::ArgumentList":
            kind = "__vector_base"
        else:
            continue
        yield field["offset"], kind


def complete_body(native, address, layout, got):
    """Match every member address, vptr store and transfer including the tail call."""
    name = layout["short_name"]
    code = native.body(address)
    calls = list(fields(layout))
    if name == SIMPLE or name in COMBAT:
        names = {m["offset"]: m["name"] for m in layout["members"] if "offset" in m}
        expected = [k for k, _ in STRINGS] if name == SIMPLE else ["m_Owner", "m_ModifierId"]
        require([names[offset] for offset, _ in calls] == expected, name)
    bases = layout["bases"]
    if len(bases) == 2:
        require(bases[1]["name"] == NS + TRACKED and bases[1]["offset"] == 8, name)
        calls.append((8, TRACKED))
    if bases and bases[0]["name"] != "GameEffects::IModifierEffect":
        calls.append((0, DIPLO if name == SIMPLE else BASE))
    if not calls:
        require(code == ("ret",), address)
        return []
    expected = list(SAVE if len(calls) > 1 else ())
    if name not in (TRACKED, "AdjustPlayerDiplomaticVP"):
        load = code[len(expected)]
        match = re.fullmatch(r"mov rax,QWORD PTR \[rip\+0x\w+\] # (\w+) <vtable for (.*)\+0x\w+>", load)
        require(match and match[2] == layout["name"] and
                got[int(match[1], 16)] == "_ZTV" + symbol(match[2], "D2")[2:-4] + "E", address)
        reg = "rbx" if len(calls) > 1 else "rdi"
        expected.extend((load, "add rax,0x10", f"mov QWORD PTR [{reg}],rax"))
    for index, (offset, kind) in enumerate(calls):
        tail = index == len(calls) - 1
        if not tail:
            expected.append(f"lea rdi,[rbx+{offset:#x}]")
        elif len(calls) == 1:
            expected.append(f"add rdi,{offset:#x}")
        else:
            if offset:
                expected.append(f"add rbx,{offset:#x}")
            expected.extend(RESTORE)
        op = code[len(expected)]
        require(re.fullmatch(("jmp" if tail else "call") + r" [a-f0-9]+ <.*::~" + kind + r"\(\)@plt>", op),
                f"{address}: expected {kind} at {offset:#x}, found {op}")
        expected.append(op)
    require(code == tuple(expected), address)
    return [kind for offset, kind in calls if offset]


def verify_constructors(native, layouts, tables, got, imports):
    constructors = {row["implementation"].split("::")[-1]: row["rva"]
                    for row in read_tsv(ROOT / "docs/functions/production_effects.tsv")}
    factories = {m[1]: address for address, labels in native.symbols.items() for label in labels
                 if (m := re.match(r"std::__1::shared_ptr<GameEffects::Effects::(\w+)> .*::allocate_shared<", label))}
    require(len(constructors) == 37, "production constructor coverage")
    diplomacy = {row["implementation"].split("::")[-1]: row["rva"]
                 for row in read_tsv(ROOT / "docs/functions/diplomacy_products.tsv")}
    require(len(diplomacy) == 22, "diplomacy constructor coverage")
    growth = {row["implementation"].split("::")[-1]: row["rva"]
              for row in read_tsv(ROOT / "docs/functions/growth_products.tsv")}
    require(len(growth) == 21, "growth constructor coverage")
    trade_religion = {row["implementation"].split("::")[-1]: row["rva"]
                      for row in read_tsv(ROOT / "docs/functions/trade_religion_dispatch.tsv")}
    require(len(trade_religion) == 16, "trade and religion constructor coverage")
    for name, address in (constructors | diplomacy | growth | trade_religion).items():
        owner = NS + name
        layout = layouts[name]
        base, = layout["bases"]
        parent = base["name"]
        table = tables[name]
        methods = {m["name"]: hex(m["rva"]) for m in layout["members"] if m.get("rva") and
                   (name not in UNIT_COPIES or m["name"] not in ("Apply", "Remove") or
                    "ModifierObjectReference" in m["decl"])}
        if name == "GrantPlot":
            methods["Initialize"] = "0x2327cd0"  # Inherited BaseEffect implementation.
        require(base["offset"] == 0 and methods[name] == address and table["0x0"] == methods["Initialize"], name)
        if name in UNIT_COPIES:
            require(parent == "GameEffects::IModifierEffect" and "0x68" not in table, name)
            slots = ("0x28", "0x30")
        elif name in ("AlliancePlayersShareSuzerain", "AdjustPopulationFromPlot"):
            require(parent == NS + BASE and "0x68" not in table, name)
            slots = ("0x28", "0x30")
        else:
            dispatch = {NS + "AllianceEffect": ("0x23a9f50", "0x23a9fd0"),
                        NS + "UnitEffect": ("0x2371be0", "0x2371c20"),
                        NS + "CityEffect": ("0x235eb40", "0x235eb80"),
                        NS + "PlayerEffect": ("0x2370dc0", "0x2370e00")}
            require((table["0x28"], table["0x30"]) == dispatch[parent], name)
            slots = ("0x68", "0x70")
        require([table[slot] for slot in slots] == [methods["Apply"], methods["Remove"]], name)
        code = native.body(address)
        entry = symbol(owner, "C2")
        load = re.fullmatch(r"mov rax,QWORD PTR \[rip\+0x\w+\] # (\w+) <vtable for (.*)\+0x\w+>", code[3])
        tail = ["add rax,0x10", "mov QWORD PTR [rbx],rax"]
        for offset, kind in fields(layout):
            tail.extend(("xorps xmm0,xmm0", f"movups XMMWORD PTR [rbx+{offset:#x}],xmm0"))
            if name == "AdjustPopulationFromPlot":
                require(kind == "shared_ptr" and offset == 16, name)
            elif name in trade_religion:
                require(kind == "shared_ptr" and offset == (16 if parent == NS + "UnitEffect" else 8), name)
            elif name in diplomacy:
                require(kind == "shared_ptr" and offset == 8, name)
            else:
                require(kind == "basic_string", name)
                tail.append(f"mov QWORD PTR [rbx+{offset + 16:#x}],0x0")
        fixed = [m["offset"] for m in layout["members"] if m.get("type") in
                 ("GameCore::FixedPoint", "GameEffects::ArgumentNumeric") and "offset" in m]
        if fixed:
            offset, = fixed
            tail.extend((f"add rbx,{offset:#x}", *RESTORE, "jmp 1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>"))
            imports[0x1e4f8f0] = "_ZN11FixedPointTILj8EEC2Ev"
        else:
            tail.extend(("pop rbx", "ret"))
        require(load and load[2] == owner and got[int(load[1], 16)] == "_ZTV" + entry[2:-4] + "E" and
                code[2].endswith(f"<{parent}::{parent.split('::')[-1]}()@plt>") and
                code == SAVE + code[2:4] + tuple(tail), name)
        imports[int(code[2].split()[1], 16)] = symbol(parent, "C2")
        factory = native.body(factories[name])
        # Value initialization covers the complete product following libc++'s shared control block.
        # The fixed-point products keep the control block in r15.
        start, reg = (24, "r15") if fixed else (25, "r13")
        chunks, remainder = divmod(layout["size"], 16)
        stores = [f"movups XMMWORD PTR [{reg}+{24 + 16 * i:#x}],xmm0" for i in reversed(range(chunks))]
        if remainder:
            require(remainder == 8, name)
            stores.append(f"mov QWORD PTR [{reg}+{24 + 16 * chunks:#x}],0x0")
        if chunks:
            stores.insert(0, "xorps xmm0,xmm0")
        end = start + 6 + len(stores)
        call = factory[end]
        require(factory[start:start + 2] == (f"mov rbx,{reg}", "add rbx,0x18") and
                factory[start + 5:end] == (*stores, "mov rdi,rbx") and
                call.endswith(f"<{owner}::{name}()@plt>"), name)
        imports[int(call.split()[1], 16)] = entry


def verify_native(native, records):
    types = native.folder / "types.jsonl"
    slots = native.folder.parent / "graph/slots.tsv"
    require(digest(types) == TYPES and digest(slots) == SLOTS, "wrong XP2 indexes")
    owners = defaultdict(dict)
    for row in read_tsv(native.folder / "methods.tsv"):
        a = row["rva"]
        if a in records:
            name = row["owner"].removeprefix(NS)
            require(records[a]["implementation"] == NS + name + "::~" + name and
                    row["declaration"] == ("" if name in (TRACKED, GRANT) else "virtual ") + "~" + name + "();", a)
            raw, = native.raw[a]
            variant = raw[0][-4:-2]
            require(variant in ("D2", "D0") and raw[0] == symbol(row["owner"], variant)
                    and variant not in owners[name], a)
            owners[name][variant] = a
    require(sum(map(len, owners.values())) == len(records) == 794 and len(owners) == 727, "effect inventory")
    layouts = {}
    with types.open() as stream:
        for line in stream:
            if NS in line and (t := json.loads(line))["name"] == NS + t["short_name"]:
                layouts[t["short_name"]] = t
    tables = defaultdict(dict)
    for row in read_tsv(slots):
        name = row["owner"].removeprefix(NS)
        if name in owners and row["owner"].startswith(NS):
            table = tables[name]
            require(row["owner"] == row["rtti"] and row["subobject"] == "0" and row["slot"] not in table, name)
            table[row["slot"]] = row["target"] or row["external"]
    releases = {}
    for a, labels in native.symbols.items():
        for label in labels:
            m = re.fullmatch(r"std::__1::__shared_ptr_emplace<GameEffects::Effects::(\w+), .*>::__on_zero_shared\(\)", label)
            if m and m[1] in owners:
                require(m[1] not in releases, label)
                releases[m[1]] = native.body(a)
    got = {int(addr, 16): name for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    imports = {DELETE: "_ZdlPv"}
    verify_constructors(native, layouts, tables, got, imports)
    cleanup = {}
    abstract = set()
    for name, entries in owners.items():
        layout = layouts[name]
        if name in EFFECT_VECTORS:
            first, second, offset = EFFECT_VECTORS[name]
            def vector_type(t):
                value = t if t in ("int", "FixedPointT<8>") else "GameCore::" + t
                return f"Types::Vector<{value}, Types::LinearAlloc::Default<1, 0> >"
            members = [(m["offset"], m["type"]) for m in layout["members"] if "offset" in m]
            first_offset = 16 if name == SLOTS_EFFECT else 8
            fields = [(first_offset, vector_type(first)), (offset, vector_type(second))]
            if name == SLOTS_EFFECT:
                fields.insert(0, (8, "GameCore::GovernmentTypes"))
            if name == "AdjustBuildingProduction":
                fields.insert(1, (32, "int"))
            base = "GameEffects::IModifierEffect" if name == UNIT_PRODUCTION else NS + "CityEffect"
            if name in (SLOTS_EFFECT, TRADE_EFFECT):
                base = NS + "PlayerEffect"
            require(len(layout["bases"]) == 1 and layout["bases"][0]["name"] == base and
                    layout["size"] == offset + 24 and members == fields, name)
        dispatch = {
            "AllianceEffect": ("0x2597930", "0x23a9f50", "0x23a9fd0", "__cxa_pure_virtual", 0x3b20268),
            "BeliefEffect": ("0x246b030", "0x235e8b0", "0x235e8f0", "0x235e930", 0x3b13ce0),
            "UnitEffect": ("0x2424860", "0x2371be0", "0x2371c20", "0x2371c60", 0x3b16490),
            "DistrictEffect": ("0x2480e50", "0x2369460", "0x23694a0", "0x23694e0", 0x3b09f70),
            "TradeRouteEffect": ("0x2592790", "0x23af6c0", "0x23af700", "__cxa_pure_virtual", 0x3b09c70),
            "GovernorEffect": ("0x25834f0", "0x23adf10", "0x23adf50", "__cxa_pure_virtual", 0x3b08490),
        }
        if name in dispatch:
            ctor, apply, remove, fallback, vtable = dispatch[name]
            interface = "I" + name.removesuffix("Effect") + "Interface"
            table = tables[name]
            constructor = native.body(ctor)
            require(layout["size"] == 8 and layout["bases"][0]["name"] == NS + BASE and
                    table["0x28"] == apply and table["0x30"] == remove and
                    table["0x68"] == "__cxa_pure_virtual" and table["0x70"] == fallback and
                    (fallback == "__cxa_pure_virtual" or native.body(fallback) == ("xor eax,eax", "ret")) and
                    constructor == SAVE + ("call 1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>",
                                           constructor[3], "add rax,0x10", "mov QWORD PTR [rbx],rax", "pop rbx", "ret") and
                    constructor[3].startswith("mov rax,QWORD PTR [rip+") and
                    f"# {vtable:x} <vtable for {NS}{name}+" in constructor[3] and
                    got[vtable] == f"_ZTVN11GameEffects7Effects{len(name)}{name}E", name)
            imports[0x1f92e60] = symbol(NS + BASE, "C2")
            for slot, typed in (("0x28", "0x68"), ("0x30", "0x70")):
                body = native.body(table[slot])
                if name == "AllianceEffect":
                    require("QueryInterface<GameEffects::IAllianceInterface>()@plt" in body[10] and
                            body[15] == "call QWORD PTR [rcx]" and body[20] == body[24] and
                            "EditValidPlayer" in body[20] and body[30] == f"mov rcx,QWORD PTR [rcx+{typed}]" and
                            body[39:41] == ("jmp rcx", "xor eax,eax"), name)
                    continue
                if name == "BeliefEffect":
                    # GetBelief returns the tuple through rax and rdx. Save the typed slot across that call.
                    require("QueryInterface<GameEffects::IBeliefInterface>()@plt" in body[5] and
                            body[9] == f"mov r14,QWORD PTR [rcx+{typed}]" and
                            body[12:16] == ("call QWORD PTR [rcx]", "mov rdi,rbx", "mov rsi,rax", "mov rax,r14") and
                            body[19:] == ("jmp rax", "xor eax,eax", "add rsp,0x8", "pop rbx", "pop r14", "ret"), name)
                    continue
                require(f"QueryInterface<GameEffects::{interface}>()@plt" in body[3] and
                        body[8] == "call QWORD PTR [rcx]" and body[12] == f"mov rcx,QWORD PTR [rcx+{typed}]" and
                        body[-4:] == ("jmp rcx", "xor eax,eax", "pop rbx", "ret"), name)
        cleanup[name] = complete_body(native, entries["D2"], layout, got) if "D2" in entries else []
        if name == TRACKED:
            require(name not in tables and "D0" not in entries, name)
            continue
        if name == GRANT:
            call = re.fullmatch(r"jmp ([0-9a-f]+) <" + NS + name + "::~" + name + r"\(\)@plt>", releases[name][1])
            require(set(tables[name]) == {hex(i) for i in range(0, 88, 8)} and "D0" not in entries and
                    releases[name][0] == "add rdi,0x18" and call, name)
            imports[int(call[1], 16)] = symbol(NS + name, "D2")
            continue
        root = name
        while root not in (BASE, SIMPLE, DIPLO):
            base = layouts[root]["bases"][0]
            require(base["offset"] == 0 and base["access"] == "public", name)
            if base["name"] == "GameEffects::IModifierEffect":
                break
            root = base["name"].removeprefix(NS)
        target = name if "D2" in entries else root
        table = tables[name]
        require(table["0x58"] == owners[target]["D2"] and table["0x60"] == entries["D0"], name)
        code = native.body(entries["D0"])
        if "__cxa_pure_virtual" in table.values():
            require(code == ("ud2",) and name not in releases, name)
            abstract.add(name)
            continue
        call = re.fullmatch(r"call ([a-f0-9]+) <GameEffects::Effects::(\w+)::~(\w+)\(\)@plt>", code[2])
        require(call and call[2] == call[3] == target and code == SAVE + (code[2],) + RESTORE +
                ("jmp 1e79f60 <operator delete(void*)@plt>",), name)
        imports[int(call[1], 16)] = symbol(NS + target, "D2")
        require(releases[name] in (("add rdi,0x18", "jmp " + code[2][5:]),
                                   ("mov rax,QWORD PTR [rdi+0x18]", "add rdi,0x18", "jmp QWORD PTR [rax+0x58]")), name)
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
    require(len(releases) == 715 and len(abstract) == 11, "factory inventory")
    return cleanup, abstract


def check():
    records = {r["rva"]: r for r in read_tsv(ROOT / "docs/functions/effect_lifetimes.tsv")}
    cleanup, abstract = verify_native(Native(), records)
    print(f"Verified {len(records)} XP2 destructor entries across {len(cleanup)} types")
    verify_host(records, cleanup, abstract)


def emitted(headers, names, extra=()):
    source = [f'#include "{h}"' for h in sorted(headers)]
    source.extend(extra)
    if SIMPLE in names:
        for _, field in STRINGS:
            source.append(f'extern "C" const void* addr_{field}({NS}{SIMPLE}* p) {{ return &p->{field}; }}')
    for name in names:
        source.append(f"""using T_{name} = {NS}{name};
extern "C" void drop_{name}(T_{name}* p) {{ delete p; }}
extern "C" void end_{name}(T_{name}* p) {{ p->T_{name}::~T_{name}(); }}
extern "C" void release_{name}(T_{name}* p) {{ p->~T_{name}(); }}
""")
    with TemporaryDirectory() as directory:
        path = Path(directory) / "effects.o"
        subprocess.run(["clang++-18", "-std=c++20", "-O2", "-fPIC", "-fno-inline", "-ffunction-sections",
                        "-Wno-inconsistent-missing-override", *eastl_flags(), "-I", ROOT / "include",
                        "-x", "c++", "-c", "-o", path, "-"], input="\n".join(source), text=True, check=True)
        code = functions(objdump(path, "-drw", "-Mintel", "--no-show-raw-insn"))

    def relocate(op):
        match = re.search(r" R_X86_64_\w+ (\w+)-0x4$", op)
        return op if not match else op.split()[0] + " " + match[1]

    return {name: tuple(map(relocate, ops)) for name, ops in code.items()}


def host_cleanup(code, end):
    if end == ("ret",):
        return []
    jump, = end
    require(re.fullmatch(r"jmp _ZN\w+D[12]Ev", jump), jump)
    return [op.split()[1] for op in code[jump[4:]] if op.startswith(("jmp ", "call "))]


def check_strings(code):
    body = code[code["end_" + SIMPLE][0][4:]]
    calls = [i for i, op in enumerate(body) if op.startswith("call ")]
    require(len(calls) == len(STRINGS), SIMPLE)
    for index, (i, (_, field)) in enumerate(zip(calls, STRINGS)):
        address, ret = code["addr_" + field]
        match = re.fullmatch(r"lea rax,\[rdi\+(0x[0-9a-f]+)\]", address)
        require(match and ret == "ret", field)
        setup = f"lea rdi,[rbx+{match[1]}]" if index else f"add rdi,{match[1]}"
        require(body[i - 1] == setup, f"{SIMPLE}: expected cleanup of {field}")


def check_lifetime_tag(owner, address, source):
    if owner == "AttachModifierEffect":
        declaration = r"    ~AttachModifierEffect\(\) override = default;"
    elif owner in (BASE, DIPLO, UNIT_PRODUCTION, *UNIT_COPIES):
        declaration = r"    virtual ~" + owner + r"\b"
    else:
        declaration = r"(?:class|struct) " + owner + r"\b"
    pattern = r"// Linux XP2 RVA [^\n]*\b" + address + r"\b[^\n]*\n" + declaration
    require(re.search(pattern, source), f"{address}: misplaced lifetime tag")


def verify_host(records, cleanup, abstract):
    headers = {r["header"] for r in records.values()}
    source = {h: (ROOT / "include" / h).read_text() for h in headers}
    inherited = set()
    for address, record in records.items():
        owner = record["implementation"].split("::~")[1]
        if not cleanup[owner] and re.search(r"struct " + owner + r" : (Belief|City|District|Governor|Player|TradeRoute|Unit)Effect \{",
                                           source[record["header"]]):
            inherited.add(owner)
        check_lifetime_tag(owner, address, source[record["header"]])
    # Probe the adapters directly so converting a product does not invalidate
    # the cleanup reference for the remaining simulator effects.
    bases = (BASE, "CityEffect", "PlayerEffect")
    probes = [f"""using Adapter_{base} = Simulation::Modifiers::EffectAdapter<{NS}{base}>;
extern "C" void end_adapter_{base}(Adapter_{base}* p) {{ p->Adapter_{base}::~Adapter_{base}(); }}
""" for base in bases]
    code = emitted(headers, cleanup, probes)
    check_strings(code)
    # The complete and deleting destructors follow the eleven interface methods.
    contexts = {code["end_adapter_" + base][0][4:] for base in bases}
    require(len(contexts) == 3 and all("13EffectAdapter" in d for d in contexts), "effect adapters")
    require(code[code["end_" + BASE][0][4:]] == ("ret",), "native base owns no context")
    library = {"shared_ptr": "__shared_ptr", "Vector": "vector", "__vector_base": "vector",
               "BasicT": "basic_string", "basic_string": "basic_string", TRACKED: TRACKED}
    for name, members in cleanup.items():
        end = code["end_" + name]
        release = code["release_" + name]
        drop = code["drop_" + name]
        virtual = ("mov rax,QWORD PTR [rdi]", "jmp QWORD PTR [rax+0x58]")
        if release == virtual:
            expected = ("test rdi,rdi", f"je b <drop_{name}+0xb>", "mov rax,QWORD PTR [rdi]",
                        "jmp QWORD PTR [rax+0x60]", "ret")
        elif end == ("ret",):
            expected = ("test rdi,rdi", "jne _ZdlPv", "ret")
        else:
            expected = (("test rdi,rdi", f"je 17 <drop_{name}+0x17>") + SAVE + ("call " + end[0][4:],) +
                        RESTORE + ("jmp _ZdlPv", "ret"))
        require(drop == expected and release in (virtual, end), f"{name}: unexpected callers {drop}, {release}")
        require(name not in abstract or release == virtual, name)
        if name in inherited:
            require(end == code["end_" + BASE] and release == virtual and not members,
                    f"{name}: expected inherited BaseEffect cleanup")
        calls = host_cleanup(code, end)
        kinds = [library[k] for k in members]
        if name in UNIT_COPIES:
            require(release == virtual and members == (["basic_string"] if name.endswith("Tag") else []), name)
        if name == "AdjustUnitBuildCharges":
            kinds = ["_Function_base"]
        if name == "AdjustPlayerValidBuilding":
            kinds.append("_Function_base")
        if name == SIMPLE or end == code["end_" + SIMPLE]:
            kinds = [library[k] for k in cleanup[SIMPLE]] + [DIPLO]
        elif name in EFFECT_VECTORS:
            first, second, offset = EFFECT_VECTORS[name]
            # Clang appends the requires-clause to the Vector destructor symbol.
            def vector_destructor(t):
                element = "i" if t == "int" else f"N8GameCore{len(t)}{t}E"
                if t == "FixedPointT<8>":
                    element = "11FixedPointTILj8EE"
                return f"_ZN5Types6VectorI{element}NS_11LinearAlloc7DefaultILj1ELj0EEEED2Ev"
            require(release == virtual and members == ["Vector", "Vector"] and
                    len(calls) == (2 if name == UNIT_PRODUCTION else 3) and
                    calls[0].startswith(vector_destructor(second)) and calls[1].startswith(vector_destructor(first)),
                    f"{name}: wrong vector lifetimes")
            body = code[end[0][4:]]
            if name == UNIT_PRODUCTION:
                # The direct IModifierEffect base has no destructor call.
                require(body[5:] == (f"add rdi,{offset:#x}", "call " + calls[0], "add rbx,0x8",
                                     *RESTORE, "jmp " + calls[1]), f"{name}: wrong member offsets")
                continue
            require(calls[2] == symbol(NS + BASE, "D2"), f"{name}: wrong base cleanup")
            first_offset = 16 if name == SLOTS_EFFECT else 8
            require(body[5:9] == (f"add rdi,{offset:#x}", "call " + calls[0],
                                  f"lea rdi,[rbx+{first_offset:#x}]", "call " + calls[1])
                    and body[9:] == RESTORE + ("jmp " + calls[2],), f"{name}: wrong member offsets")
            continue
        elif name in ("AdjustCityAllMilitaryUnitsProduction", "AdjustCityCorpsArmyProduction",
                      "AdjustUnitDomainProduction", "AdjustUnitTagEraProduction"):
            require(release == virtual and members == ["basic_string"], name)
            kinds.append(BASE)
        elif name.startswith("AlliancePlayer") or name in (
                "AllianceGrantSharedVis", "AdjustUnitPillageDistrictModifier", "AddFavor", "AdjustPopulationFromPlot",
                "AdjustUnitConvertsBarbarians", "AdjustUnitEvictPercent", "AdjustUnitForeignSpread",
                "AdjustUnitInitiationYield", "AdjustUnitNoForeignSpread", "AdjustUnitSpreadCharges",
                "GrantReligiousPressureVersusEmergencyMembers"):
            require(release == virtual and members == ["shared_ptr"], name)
            kinds.append(BASE)
        elif name in ("AdjustDiplomaticActionPreference", "AdjustPlotYield", "AttachModifierEffect",
                      "AttachModifierIfPromotionClassMatches",
                      "AdjustAllUnitsPurchaseCost", "EnableUnitFaithPurchase",
                      "AdjustUnitStrengthFromCulturalIdentity", "GrantUnitByClassAndApplyAbility",
                      "KillEmergencyTargetSpyInCity", "UnitTransferCityAsGiftAndApplyModifier",
                      "AttachModifierToMinorCivBonusType", "AttachModifierToPlayerType",
                      "AdjustAlliancePlayerStrengthModifier", "AdjustAttackerStrengthModifier",
                      "AdjustDefenderStrengthModifier", "AdjustUnitCombatUnitCapture"):
            kinds.append(BASE)
        elif end[0][4:] in contexts:
            kinds = ["__shared_ptr", BASE]
        elif calls and calls[-1] in contexts:
            kinds.append("EffectAdapter")
        require(len(calls) == len(kinds) and all(k in c and c.endswith("D2Ev") for k, c in zip(kinds, calls)),
                f"{name}: expected {kinds}, found {calls}")
    # Compile the key functions to force generation of abstract deleting entries.
    adapters = {}
    for module in ("GameEffects/Effects/Attachment", "GameEffects/Effects/World"):
        adapters.update(emitted([ROOT / f"src/{module}.cpp"], []))
    adapters.update(emitted([ROOT / "src/GameEffects/Effects/Diplomacy.cpp"], []))
    for name in ("AllianceEffect", "BeliefEffect", "UnitEffect", "DistrictEffect", "GovernorEffect", "TradeRouteEffect"):
        require(adapters[symbol(NS + name, "C2")] == SAVE + (
            "call " + symbol(NS + BASE, "C2"), f"mov _ZTVN11GameEffects7Effects{len(name)}{name}E",
            "add rax,0x10", "mov QWORD PTR [rbx],rax", "pop rbx", "ret"), name)
    for name in abstract:
        require(adapters[symbol(NS + name, "D0")] == ("ud2",), name)
    require(adapters[symbol("GameEffects::Effects::DoNothing", "D0")] ==
            SAVE + ("call " + symbol(NS + BASE, "D2"),) + RESTORE + ("jmp _ZdlPv",),
            "DoNothing calls the base destructor before delete")
    print(f"Verified {len(cleanup)} Clang complete, release and delete callers and {len(abstract)} abstract traps")


if __name__ == "__main__":
    check()
