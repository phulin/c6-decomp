"""Check implicit diplomacy products and shared ownership against Linux XP2.

The XP2 allocate_shared callers clear each complete product before C2. C2
itself calls the simple base, installs the derived vptr and optionally
constructs one Q8 field. Check both boundaries separately. The simulator
base uses different string and context storage, so measure the size change
when comparing the derived members. effect_lifetimes.py checks final release
and the three string destructors. Native IModifierEffect dispatch and the
pending agenda parameter and application methods are outside this check.
"""
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from effect_lifetimes import NS, RESTORE, SAVE, SIMPLE, emitted
from handler_assembly import SLOTS, check_plt, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, objdump

PREFIX = NS + "DiplomacyAgenda"
BASE = NS + SIMPLE
FIXED = "_ZN11FixedPointTILj8EEC2Ev"


def zeroes(reg, offset, size):
    """Whole-object value initialization, excluding the shared control block."""
    result = ["xorps xmm0,xmm0"]
    for i in reversed(range(size // 16)):
        pos = offset + 16 * i
        addr = reg + (f"+{pos:#x}" if pos else "")
        result.append(f"movups XMMWORD PTR [{addr}],xmm0")
    if size % 16:
        result.append(f"mov QWORD PTR [{reg}+{offset + size - 8:#x}],0x0")
    return tuple(result)


def host(products):
    # Generate both kinds of caller. Only make_shared should clear the scalars.
    source = ['#include "GameEffects/Effects/Diplomacy.hpp"', 'using namespace GameEffects::Effects;',
              'extern "C" int base_size() { return sizeof(DiplomacySimpleEffect); }']
    for product in products:
        name = product["short_name"]
        source.append(f"""
#include "{ROOT}/src/GameEffects/Effects/{name}.cpp"
extern "C" void init_{name}(void* p) {{ ::new(p) {name}; }}
std::shared_ptr<DiplomacyBaseEffect> share_{name}() {{ return std::make_shared<{name}>(); }}
""")
    with TemporaryDirectory() as folder:
        path = Path(folder) / "products.cpp"
        path.write_text("\n".join(source))
        return emitted([path], [])


def check_caller(owner, caller, size, delta, sym, code, imports):
    name = owner.split("::")[-1]
    i, = [i for i, op in enumerate(caller) if f"<{owner}::{name}()@plt>" in op]
    imports[int(caller[i].split()[1], 16)] = sym
    stores = zeroes("rbx", 24, size)
    start = i - len(stores) - 1
    require(caller[start-5:start-3] == ("mov r15,rbx", "add r15,0x18")
            and caller[start:i] == stores + ("mov rdi,r15",)
            and caller[i+3:i+5] == ("mov QWORD PTR [r14],r15", "mov QWORD PTR [r14+0x8],rbx"), name)

    typed = sym[2:-4] + "E"
    require(code["init_" + name] == ("jmp " + sym,) and
            code["_ZSt10_ConstructI" + typed + "JEEvPT_DpOT0_"] ==
            zeroes("rdi", 0, size + delta) + ("jmp " + sym,), name)
    require(code["_ZSt10destroy_atI" + typed + "EvPT_"] ==
            ("mov rax,QWORD PTR [rdi]", "jmp QWORD PTR [rax]"), name)


def check():
    native = Native()
    types = native.folder / "types.jsonl"
    slots = native.folder.parent / "graph/slots.tsv"
    require(digest(types) == TYPES and digest(slots) == SLOTS, "unexpected XP2 indexes")
    with types.open() as stream:
        layouts = {t["name"]: t for line in stream if BASE in line and
                   ((t := json.loads(line))["name"].startswith(PREFIX) or t["name"] == BASE)}
    base_size = layouts.pop(BASE)["size"]
    records = {r["implementation"]: r["rva"] for r in read_tsv(ROOT / "docs/functions/diplomacy_effects.tsv")
               if r["implementation"].startswith(PREFIX)}
    supports = {row["owner"]: row["target"] for row in read_tsv(slots)
                if row["owner"] in layouts and row["slot"] == "0x38"}
    callers = {}
    for address, labels in native.symbols.items():
        for label in labels:
            if PREFIX not in label:
                continue
            match = re.search(r"shared_ptr<(" + PREFIX + r"\w+)>::allocate_shared<", label)
            if match:
                require(match[1] not in callers, label)
                callers[match[1]] = native.body(address)
    got = {int(addr, 16): name for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    imports = {0x1f6ef40: symbol(BASE, "C2"), 0x1e4f8f0: FIXED}
    code = host(layouts.values())
    delta = int(code["base_size"][0].split(",")[1], 16) - base_size
    require(code[FIXED] == native.body("0x1fceb60") == ("mov DWORD PTR [rdi],0x0", "ret"), FIXED)
    for owner, layout in layouts.items():
        name = layout["short_name"]
        base, = layout["bases"]
        ctor, = [m for m in layout["members"] if m["name"] == name]
        address = records.pop(owner + "::" + name)
        sym = symbol(owner, "C2")
        require(base["decl"] == "public " + BASE and base["offset"] == 0 and ctor["artificial"]
                and ctor["linkage"] == sym and hex(ctor["rva"]) == address and native.raw[address][0][0] == sym, name)
        fixed = [m["offset"] for m in layout["members"] if "offset" in m and m["type"] == "GameCore::FixedPoint"]
        table = "_ZTV" + sym[2:-4] + "E"
        body = native.body(address)
        load = re.fullmatch(r"mov rax,QWORD PTR \[rip\+0x\w+\] # (\w+) <vtable for (.*)\+0x\w+>", body[3])
        require(load and load[2] == owner and got[int(load[1], 16)] == table, name)
        for shift, actual, call, vptr, tail in (
            (0, body, f"call 1f6ef40 <{BASE}::{SIMPLE}()@plt>", body[3], "jmp 1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>"),
            (delta, code[sym], "call " + symbol(BASE, "C2"), "mov " + table, "jmp " + FIXED),
        ):
            end = ("pop rbx", "ret")
            if fixed:
                offset, = fixed
                end = (f"add rbx,{offset + shift:#x}", *RESTORE, tail)
            require(actual == SAVE + (call, vptr, "add rax,0x10", "mov QWORD PTR [rbx],rax") + end, name)

        check_caller(owner, callers[owner], layout["size"], delta, sym, code, imports)
        target = records.pop(owner + "::SupportsRemove", "0x2368150")
        require(supports[owner] == target and native.body(target) == ("xor eax,eax", "ret"), name)
        if target != "0x2368150":
            require(code["_ZNK" + sym[3:-4] + "14SupportsRemoveEv"] == native.body(target), name)
    require(not records, "unmatched agenda entries")
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
    print(f"Verified {len(layouts)} implicit agenda constructors, shared callers and removal support")


if __name__ == "__main__":
    check()
