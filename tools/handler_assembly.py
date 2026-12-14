"""Compare XP2 unit handler lifetimes and virtual callers against Clang's Itanium ABI."""
import json
import re

from class_assembly import read_tsv
from inventory import ROOT, digest, require
from special_members import Native, compile_probe, objdump, relocated_body, require_return

SLOTS = "000f2824074ff04f6819c1f305137abab3de22ba873acb8968ee89588f3184db"
# Native family, simulator namespace, PLT address of D2, complete slot, deleting slot.
FAMILIES = {
    "Commands": ("unit_commands", 0x1f0bb30, "0x2d7d1c0", "0x2d7e940"),
    "Operations": ("skip_turn", 0x1ee23e0, "0x2d95620", "0x2d96880"),
}
DELETE = 0x1e79f60


def symbol(owner, variant):
    parts = owner.split("::")
    require(all(re.fullmatch(r"\w+", p, re.ASCII) for p in parts), owner)
    return "_ZN" + "".join(str(len(p)) + p for p in parts) + variant + "Ev"


def check_slots(rows, complete, deleting):
    require(all(r["subobject"] == "0" and r["owner"] == r["rtti"] for r in rows),
            f"{deleting}: secondary vtable")
    require([(r["slot"], r["target"]) for r in rows[:2]] == [("0x0", complete), ("0x8", deleting)]
            and len({r["table"] for r in rows}) == 1, f"{deleting}: wrong destructor slots")


def check_bases(types, owner, root):
    while owner != root:
        bases = types[owner]["bases"]
        require(len(bases) == 1 and bases[0]["offset"] == 0
                and bases[0]["decl"] == "public " + bases[0]["name"], f"{owner}: unsupported inheritance")
        owner = bases[0]["name"]
    require(not types[root]["bases"], f"{root}: unexpected handler base")


def compile_handlers(source):
    return compile_probe(source, ROOT / "include", compiler="clang++-18",
                         flags=("-Wno-inconsistent-missing-override",))


def check_plt(native, image, entries):
    jumps = {int(pc, 16): name for pc, name in re.findall(
        r"^(\w+)\s+R_X86_64_JUMP_SLOT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    for addr, target in entries.items():
        image.seek(addr)
        require(image.read(2) == b"\xff\x25", f"{addr:x}: unexpected PLT")
        slot = addr + 6 + int.from_bytes(image.read(4), "little", signed=True)
        require(jumps.get(slot) == target, f"{addr:x}: wrong relocation for {target}")


def check():
    native = Native()
    slot_file = native.folder.parent / "graph/slots.tsv"
    require(digest(slot_file) == SLOTS, "unexpected XP2 vtable index")
    types = {}
    with (native.folder / "types.jsonl").open() as stream:
        for line in stream:
            if "GameCore::Unit::" in line:
                t = json.loads(line)
                if t["name"].startswith(("GameCore::Unit::Commands::", "GameCore::Unit::Operations::")):
                    types[t["name"]] = t
    slots = {name: [] for name in types}
    for r in read_tsv(slot_file):
        if r["owner"] in slots:
            slots[r["owner"]].append(r)
    modules = {r["rva"]: r["module"] for r in read_tsv(ROOT / "docs/scaffold_inventory.tsv")}
    records = {r["rva"]: r["implementation"] for r in read_tsv(ROOT / "docs/functions/unit_handler_lifetimes.tsv")}
    methods = {r["rva"]: r for r in read_tsv(native.folder / "methods.tsv") if r["rva"] in records}
    base_source = '#include "c6/unit_commands/unit_commands.hpp"\n'
    source = "".join(f'#include "{p}.hpp"\n' for p in sorted({modules[a] for a in records}))
    imports = {DELETE: "_ZdlPv"}
    for family, (namespace, plt, complete, deleting) in FAMILIES.items():
        root = f"GameCore::Unit::{family}::BaseHandler"
        base = f"c6::{namespace}::BaseHandler"
        check_slots(slots[root], complete, deleting)
        imports[plt] = symbol(root, "D2")
        require(native.raw[complete] == [(imports[plt], 1)] and native.body(complete) == ("ret",)
                and native.raw[deleting] == [(symbol(root, "D0"), 2)] and native.body(deleting) == ("ud2",)
                and any(r["external"] == "__cxa_pure_virtual" for r in slots[root]), root)
        require(records[complete] == base + "::~BaseHandler", base)
        base_source += f"{base}::~BaseHandler() = default;\n"
        base_source += f'extern "C" void complete_{family}({base}* p) {{ p->~BaseHandler(); }}\n'
        base_source += f'extern "C" void delete_{family}({base}* p) {{ delete p; }}\n'
    base_code = compile_handlers(base_source)
    handlers = {}
    for address, impl in records.items():
        owner = methods[address]["owner"]
        family = owner.split("::")[2]
        namespace, plt, complete, deleting = FAMILIES[family]
        root = f"GameCore::Unit::{family}::BaseHandler"
        base = f"c6::{namespace}::BaseHandler"
        target, method = impl.rsplit("::", 1)
        require(method == "~" + target.split("::")[-1], impl)
        text = (ROOT / "src" / (modules[address] + ".cpp")).read_text()
        require(re.search(rf"// Linux XP2 RVA {address}\n(?:// Linux XP2 RVA 0x\w+\n)?"
                          rf"{method[1:]}::{method}\(\) = default;", text), impl)
        check_bases(types, owner, root)
        if owner == root:
            require(target == base, address)
            if address == deleting:
                require(base_code[symbol(base, "D0")] == ((b"\x0f\x0b", "ud2"),), address)
            else:
                require(address == complete, address)
                for variant in ("D1", "D2"):
                    require_return(base_code[symbol(base, variant)], address)
                # Complete uses slot zero. Delete has the null guard and uses slot one.
                for prefix, raw in [("complete", "488b07ff20"), ("delete", "4885ff7406488b07ff6008c3")]:
                    require(relocated_body(base_code[prefix + "_" + family], {}) == bytes.fromhex(raw), base)
            continue
        check_slots(slots[owner], complete, address)
        require(native.raw[address] == [(symbol(owner, "D0"), 18)], address)
        require(methods[address]["declaration"] == "virtual ~" + owner.split("::")[-1] + "();", owner)
        source += f"static_assert(std::is_same_v<{owner}, {target}> && !std::is_abstract_v<{target}>);\n"
        source += f"{impl}() = default;\n"
        source += f'extern "C" {base}* cast_{address}({target}* p) {{ return p; }}\n'
        handlers[address] = (target, base, plt)
    code = compile_handlers(source)
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
        for address, (target, base, plt) in handlers.items():
            pc = int(address, 16)
            image.seek(pc)
            # XP2 shares D2 directly in slot zero. Current Clang can emit a tail jump to it.
            for variant in ("D1", "D2"):
                require(relocated_body(code[symbol(target, variant)], {symbol(base, "D2"): 5})
                        == b"\xe9" + bytes(4), f"{address}: additional cleanup")
            require(relocated_body(code["cast_" + address], {}) == bytes.fromhex("4889f8c3"),
                    f"{address}: adjusted this")
            original = image.read(18)
            rebuilt = relocated_body(code[symbol(target, "D0")],
                                     {symbol(base, "D2"): plt - pc, "_ZdlPv": DELETE - pc})
            require(rebuilt == original, f"{address}: deleting destructor changed")
    print(f"Verified {len(handlers)} deleting destructors, their complete slots and both base callers")


if __name__ == "__main__":
    check()
