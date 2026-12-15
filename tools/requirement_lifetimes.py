"""Audit XP2 requirement construction, virtual cleanup and deleting slots."""
import json
import re

from class_assembly import read_tsv
from handler_assembly import DELETE, SLOTS, check_plt, check_slots, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, compile_probe, objdump, relocated_body

# Native complete slot, deleting slot, constructor PLT, destructor PLT.
BASES = {
    "SimpleRequirementSet": ("0x23f88b0", "0x2336710", 0x1f41f50, 0x1e27930),
    "ConstRequirement": ("0x2436f40", "0x2430ba0", 0x1e49240, 0x1f6a070),
    "CollectionRequirement": ("0x23f8980", "0x2339540", None, 0x1e30e80),
    "SimpleRequirement": ("0x23f8ad0", "0x233abb0", None, None),
}


def vtable(owner):
    return "_ZTV" + symbol(owner, "C2")[2:-4] + "E"


def constructor(code, owner, base, pc, plt, slot, *, arguments="v"):
    # Resolve the GOT load as well as the direct base constructor call.
    body = list(code)
    data, instruction = body[3]
    require(data == bytes.fromhex("488b0500000000") and
            instruction.endswith(" c: R_X86_64_REX_GOTPCRELX " + vtable(owner) + "-0x4"), owner)
    body[3] = (data[:3] + (slot - pc - 16).to_bytes(4, "little", signed=True), "")
    return relocated_body(body, {symbol(base, "C2")[:-1] + arguments: plt - pc})


def member_calls(body):
    """Follow this-relative addresses through register moves and stack spills."""
    regs = {"rdi": 0}
    for line in body:
        if m := re.fullmatch(r"mov ([^,]+),(.+)", line):
            regs[m[1]] = regs.get(m[2])
        elif m := re.fullmatch(r"lea (\w+),\[(\w+)\+(0x\w+)\]", line):
            regs[m[1]] = regs[m[2]] + int(m[3], 16)
        elif (m := re.fullmatch(r"add (\w+),(0x\w+)", line)) and regs.get(m[1]) is not None:
            regs[m[1]] += int(m[2], 16)
        elif line.startswith(("call ", "jmp ")):
            yield line.split()[1], regs["rdi"]
            if line.startswith("jmp "):
                return


def check_constant(native, types, code, target, imports):
    address, _, _, _ = BASES["ConstRequirement"]
    owner = "GameEffects::Requirements::ConstRequirement"
    base = "GameEffects::IRequirement"
    for name, parent, offset in [(owner, base, 0), ("GameEffects::Requirements::SimpleRequirement", base, 0),
                                 (base, "std::__1::enable_shared_from_this<GameEffects::IRequirement>", 8)]:
        edge, = types[name]["bases"]
        require((edge["name"], edge["offset"], edge["access"]) == (parent, offset, "public"), name)
    fields = [(m["name"], m["offset"]) for m in types[owner]["members"] if m["kind"] == "field"]
    require(fields == list(zip("m_Id m_Definition m_Context m_Subject m_OnStateChanged m_State m_String".split(),
                               [24, 32, 48, 64, 80, 104, 112])), owner)
    calls = list(member_calls(native.body(address)))
    require(calls == list(zip("1f26280 1f8a340 1e88af0 1e88af0 1f143f0 1f71260".split(),
                              [112, 80, 64, 48, 32, 0])), address)
    require(list(member_calls(native.body("0x243a530"))) == [("1e341c0", 8)], base)
    imports[0x1f71260] = symbol(base, "D2")

    def emitted(name):
        body = [line for _, line in code[symbol(name, "D2")]]
        refs = [line.split("PLT32 ")[1].split("-0x4")[0] for line in body if "PLT32 " in line]
        return list(zip(refs, [offset for _, offset in member_calls(body)], strict=True))

    # The host groups the three references in Parameters at +32. Expand
    # that destructor so every receiver can be compared against XP2.
    host = emitted(target)
    require(host[2] == (symbol("Simulation::Requirements::Parameters", "D2"), 32), str(host))
    host[2:3] = [(name, 32 + offset) for name, offset in emitted("Simulation::Requirements::Parameters")]
    require([offset for _, offset in host] == [offset for _, offset in calls] and
            all(part in name for (name, _), part in zip(host, [
                "basic_string", "SignalIJPKN11GameEffects12IRequirement", "IModifierObject",
                "IModifierObject", "IRequirementDefinition", symbol(base, "D2")], strict=True)), str(host))


def check_constant_callers(native, slots, code):
    complete, _, _, plt = BASES["ConstRequirement"]
    direct = native.folder.parent / "graph/direct.tsv"
    require(digest(direct) == "18b20ba9246c175b24f4db352d89c9a23185d6cb0d11998c8d31f2845b297762", str(direct))
    sites = {r["source"] for r in read_tsv(direct) if r["target"] == complete}
    require(len(sites) == 214 and len(slots) == 72, "constant destruction callers")
    # One deleting entry per vtable. The shared allocation has two more
    # paths per concrete product, with and without a control block prefix.
    shared = {}
    for addr in sites:
        name, = native.symbols[addr]
        if name.startswith("std::__1::"):
            shared[name] = addr
    with native.image.open("rb") as image:
        for owner, rows in slots.items():
            addr = rows[1]["target"]
            check_slots(rows, complete, addr)
            sites.remove(addr)
            pc = int(addr, 16)
            image.seek(pc)
            require(native.raw[addr] == [(symbol(owner, "D0"), 18)] and
                    relocated_body(code[symbol("GameEffects::Requirements::ConstRequirement", "D0")],
                                   {symbol("GameEffects::Requirements::ConstRequirement", "D2"): plt - pc,
                                    "_ZdlPv": DELETE - pc}) == image.read(18), addr)
            if owner == "GameEffects::Requirements::ConstRequirement":
                continue
            for prefix, name in [
                (("add rdi,0x18",), f"__shared_ptr_emplace<{owner}, GameEffects::Memory::Allocator<{owner}> >::__on_zero_shared()"),
                ((), f"__compressed_pair_elem<{owner}, 1, false>::~__compressed_pair_elem()")]:
                caller = shared["std::__1::" + name]
                sites.remove(caller)
                require(native.body(caller) == prefix + (
                    f"jmp {plt:x} <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>",), caller)
    require(not sites, str(sites))


def check_leaf_construction(native, types, direct, address):
    direct = tuple(direct)
    owner = "GameEffects::Requirements::CombatTypeMatches"
    base = "GameEffects::Requirements::ConstRequirement"
    info = types[owner]
    parent, = info["bases"]
    require((parent["name"], parent["offset"], parent["access"]) == (base, 0, "public"), owner)
    require(info["size"] == types[base]["size"] == 0x88 and
            not [m for m in info["members"] if m["kind"] == "field"], owner)

    callers = [row["source"] for row in direct if row["target"] == address]
    require(len(callers) == 1, f"{address}: constructor callers {callers}")
    allocation, = callers
    require(any(f"std::__1::shared_ptr<{owner}>::allocate_shared<" in name
                for name in native.symbols[allocation]), allocation)
    body = native.body(allocation)
    zero16 = [int(match[1], 16) for line in body
              if (match := re.fullmatch(r"movups XMMWORD PTR \[rbx\+(0x[0-9a-f]+)\],xmm0", line))]
    require(zero16 == [0x8, *range(0x88, 0x17, -0x10)], str(zero16))
    zero64 = [line for line in body if line == "mov QWORD PTR [rbx+0x98],0x0"]
    require(len(zero64) == 1, str(zero64))
    ctor_calls = [i for i, line in enumerate(body)
                  if line.startswith("call ") and f"{owner}::CombatTypeMatches()@plt>" in line]
    require(len(ctor_calls) == 1, str(ctor_calls))
    ctor_call = ctor_calls[0]
    require(body.index("mov r15,rbx") < body.index("add r15,0x18") < ctor_call and
            body[ctor_call - 1] == "mov rdi,r15" and
            max(i for i, line in enumerate(body) if "movups XMMWORD PTR [rbx+0x88],xmm0" == line) < ctor_call and
            body.index(zero64[0]) < ctor_call, str(body[:ctor_call + 1]))

    factories = [row["source"] for row in direct if row["target"] == allocation]
    require(len(factories) == 1, f"{allocation}: factory callers {factories}")
    factory, = factories
    require(any(f"RequirementFactory<{owner}>::Create(" in name for name in native.symbols[factory]), factory)
    calls = native.body(factory)
    allocate = [i for i, line in enumerate(calls) if line.startswith("call ") and "allocate_shared<" in line]
    initialize = [i for i, line in enumerate(calls) if line.startswith("call ") and
                  "ConstRequirement::Initialize(GameEffects::RequirementParameters const&)@plt>" in line]
    require(len(allocate) == len(initialize) == 1 and allocate[0] < initialize[0], factory)


def check_collection(body, owner, code, target):
    fields = [m["offset"] for m in owner["members"] if m["kind"] == "field"]
    require(fields == [136, 152, 168, 176, 184, 208, 224], "collection fields")
    indirect = [l for l in body if l.startswith("call QWORD")]
    require(indirect == ["call QWORD PTR [rax+0x78]", "call QWORD PTR [rcx]",
                         "call QWORD PTR [rax+0x18]", "call QWORD PTR [rcx]",
                         "call QWORD PTR [rax+0x20]", "call QWORD PTR [rcx]"] and
            "add rbx,0x30" in body and "jne 23f89c0" in body and
            [l for l in body if l.startswith("lea rsi,")] ==
            ["lea rsi,[r12+0x88]", "lea rsi,[r12+0x98]"], "collection unbind order")
    require([l.split()[1] for l in body if l.startswith(("call 1", "jmp 1"))][:6] ==
            "1f040a0 1e8e0d0 1f26280 1fb9748 1fb9748 1efe340".split(), "collection cleanup")
    calls = [l.split("PLT32 ")[1] for _, l in code[symbol(target, "D2")] if "PLT32 " in l]
    require(len(calls) >= 7 and all(key in call for key, call in zip(
        ["Disconnect", "Item", "SimpleCollection", "CollectionArguments", "HandleD1", "HandleD1",
         "SimpleRequirementD2"], calls)), str(calls))
    disconnect = code[symbol(target, "D2")[:-4] + "10DisconnectEv"]
    calls = [l.split("PLT32 ")[1] for _, l in disconnect if "PLT32 " in l]
    observed = [c for c in calls if any(k in c for k in ("Unsubscribe", "pop_back", "reset"))]
    # The child loop body can be laid out after the function epilogue.
    require(sum("Unsubscribe" in call for call in observed) == 3 and
            [key for call in observed for key in ("pop_back", "reset") if key in call] ==
            ["pop_back", "reset"], str(observed))


def check():
    native = Native()
    records = {r["rva"]: r["implementation"] for r in read_tsv(
        ROOT / "docs/functions/requirement_lifetimes.tsv")}
    methods = {r["rva"]: r for r in read_tsv(native.folder / "methods.tsv") if r["rva"] in records}
    types_file = native.folder / "types.jsonl"
    slot_file = native.folder.parent / "graph/slots.tsv"
    require(digest(types_file) == TYPES and digest(slot_file) == SLOTS, "wrong XP2 indexes")
    slots = {r["owner"]: [] for r in methods.values()}
    types = {}
    with types_file.open() as stream:
        for line in stream:
            if "GameEffects::Requirement" in line or "GameEffects::IRequirement" in line:
                t = json.loads(line)
                if t["name"] in slots or t["name"] == "GameEffects::IRequirement":
                    types[t["name"]] = t
    constant_slots = {}
    for row in read_tsv(slot_file):
        if row["target"] == BASES["ConstRequirement"][0]:
            constant_slots[row["owner"]] = []
        if row["owner"] in constant_slots:
            constant_slots[row["owner"]].append(row)
        if row["owner"] in slots:
            slots[row["owner"]].append(row)
    got = {name: int(addr, 16) for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    source = '#include "GameEffects/Requirements/Combat.hpp"\n'
    source += ''.join(f'#include "{ROOT}/src/GameEffects/Requirements/{name}.cpp"\n'
                      for name in ("SimpleRequirement", "Collection"))
    source += """
static_assert(std::is_same_v<Simulation::Requirements::Leaf, GameEffects::RequirementReference>);
static_assert(!std::is_base_of_v<GameEffects::Requirements::SimpleRequirement, GameEffects::Requirements::ConstRequirement>);
extern "C" void drop_interface(GameEffects::IRequirement* p) { delete p; }
extern "C" void end_interface(GameEffects::IRequirement* p) { p->~IRequirement(); }
"""
    derived = '#include "GameEffects/Requirements/Collection.hpp"\n#include "GameEffects/Requirements/Combat.hpp"\n'
    for address, impl in records.items():
        target, method = impl.rsplit("::", 1)
        owner = methods[address]["owner"]
        require(owner == target, address)
        if method.lstrip("~") not in BASES:
            module = {"TestAll": "SimpleRequirement", "TestAny": "SimpleRequirement",
                      "CombatTypeMatches": "Combat"}.get(method.lstrip("~"), "Collection")
            text = (ROOT / f"src/GameEffects/Requirements/{module}.cpp").read_text()
            definition = "::".join(impl.split("::")[-2:]) + "() = default;"
            require(f"// Linux XP2 RVA {address}\n{definition}" in text, address)
            derived += impl + "() = default;\n"
        if not method.startswith("~"):
            source += f'extern "C" void init_{address}({target}* p) {{ new (p) {target}; }}\n'
        elif method[1:] in BASES:
            source += f'extern "C" void drop_{address}({target}* p) {{ delete p; }}\n'
            source += f'extern "C" void end_{address}({target}* p) {{ p->{method}(); }}\n'

    def compile_unit(text):
        return compile_probe(text, ROOT / "include", compiler="clang++-18",
                             flags=("-fPIC", "-fno-inline", "-Wno-inconsistent-missing-override"))

    # Keep the base calls visible even when Clang can merge the entire
    # derived complete destructor with its base in a single translation unit.
    code = compile_unit(source)
    require(relocated_body(code["drop_interface"], {}) == bytes.fromhex("4885ff7406488b07ff6008c3") and
            relocated_body(code["end_interface"], {}) == bytes.fromhex("488b07ff20"), "interface dispatch")
    check_constant_callers(native, constant_slots, code)
    direct = native.folder.parent / "graph/direct.tsv"
    require(digest(direct) == "18b20ba9246c175b24f4db352d89c9a23185d6cb0d11998c8d31f2845b297762", str(direct))
    check_leaf_construction(native, types, read_tsv(direct), "0x25080c0")
    leaf_code = compile_unit(derived)
    imports = {DELETE: "_ZdlPv"}
    with native.image.open("rb") as image:
        for address, impl in records.items():
            pc = int(address, 16)
            image.seek(pc)
            owner = methods[address]["owner"]
            target, method = impl.rsplit("::", 1)
            name = types[owner]["short_name"]
            if name in BASES:
                base = owner
            else:
                parent, = types[owner]["bases"]
                require(parent["offset"] == 0 and parent["access"] == "public", address)
                base = parent["name"]
            root = types[base]["short_name"]
            complete, deleting, ctor, dtor = BASES[root]
            if not method.startswith("~"):
                require(methods[address]["declaration"] == name + "();" and
                        native.raw[address] == [(symbol(owner, "C2"), 25)], address)
                imports[ctor] = symbol(base, "C2")
                original = image.read(25)
                for suffix in ("C1", "C2"):
                    require(constructor(leaf_code[symbol(target, suffix)], target, base, pc, ctor,
                                        got[vtable(owner)]) == original, address)
                require(relocated_body(code["init_" + address], {symbol(target, "C1"): 5})
                        == b"\xe9" + bytes(4), address)
                continue

            require(methods[address]["declaration"] == f"virtual ~{name}();", address)
            if owner == base:
                check_slots(slots[owner], complete, deleting)
                require(symbol(base, "D2") in dict(native.raw[complete]), complete)
                require(relocated_body(code["drop_" + address], {}) ==
                        bytes.fromhex("4885ff7406488b07ff6008c3"), address)
                require(relocated_body(code["end_" + address], {}) == bytes.fromhex("488b07ff20"), address)
                if address == complete:
                    if name == "ConstRequirement":
                        check_constant(native, types, code, target, imports)
                        continue
                    if name == "CollectionRequirement":
                        check_collection(native.body(address), types[owner], code, target)
                    require(code[symbol(target, "D1")] == code[symbol(target, "D2")], address)
                    continue
                require(address == deleting, address)
                if name != "ConstRequirement":
                    require(native.raw[address] == [(symbol(owner, "D0"), 2)] and
                            any(r["external"] == "__cxa_pure_virtual" for r in slots[owner]) and
                            relocated_body(code[symbol(target, "D0")], {}) == image.read(2) == b"\x0f\x0b",
                            address)
                    continue
            else:
                check_slots(slots[owner], complete, address)
                # XP2 aliases the complete slot to base D2. Require a single
                # unadjusted jump before resolving the host D1 to that same PLT.
                for variant in ("D1", "D2"):
                    require(relocated_body(leaf_code[symbol(target, variant)], {symbol(base, "D2"): 5})
                            == b"\xe9" + bytes(4), address)
            entries = code if owner == base else leaf_code
            imports[dtor] = symbol(base, "D2")
            require(native.raw[address] == [(symbol(owner, "D0"), 18)] and
                    relocated_body(entries[symbol(target, "D0")],
                                   {symbol(target, "D2" if owner == base else "D1"): dtor - pc, "_ZdlPv": DELETE - pc})
                    == image.read(18), address)
        check_plt(native, image, imports)
    print(f"Verified {len(records)} requirement lifetime records and 214 constant destruction callers")


if __name__ == "__main__":
    check()
