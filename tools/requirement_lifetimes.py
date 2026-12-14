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
            if "GameEffects::Requirement" in line:
                t = json.loads(line)
                if t["name"] in slots:
                    types[t["name"]] = t
    for row in read_tsv(slot_file):
        if row["owner"] in slots:
            slots[row["owner"]].append(row)
    got = {name: int(addr, 16) for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    source = ''.join(f'#include "{ROOT}/src/c6/requirements/{name}.cpp"\n'
                     for name in ("requirements", "collection"))
    derived = '#include "c6/requirements/collection.hpp"\nnamespace c6::requirements {\n'
    for address, impl in records.items():
        target, method = impl.rsplit("::", 1)
        owner = methods[address]["owner"]
        source += f"static_assert(std::is_same_v<{owner}, {target}>);\n"
        if method.lstrip("~") not in BASES:
            module = "requirements" if method.lstrip("~") in ("TestAll", "TestAny") else "collection"
            text = (ROOT / f"src/c6/requirements/{module}.cpp").read_text()
            definition = impl.removeprefix("c6::requirements::") + "() = default;"
            require(f"// Linux XP2 RVA {address}\n{definition}" in text, address)
            derived += definition + "\n"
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
    leaf_code = compile_unit(derived + "}")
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
            host = "c6::requirements::" + root
            if not method.startswith("~"):
                require(methods[address]["declaration"] == name + "();" and
                        native.raw[address] == [(symbol(owner, "C2"), 25)], address)
                imports[ctor] = symbol(base, "C2")
                original = image.read(25)
                for suffix in ("C1", "C2"):
                    require(constructor(leaf_code[symbol(target, suffix)], target, host, pc, ctor,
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
                    # The two host base bodies are partial. Only check their call boundaries.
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
                    require(relocated_body(leaf_code[symbol(target, variant)], {symbol(host, "D2"): 5})
                            == b"\xe9" + bytes(4), address)
            entries = code if owner == base else leaf_code
            imports[dtor] = symbol(base, "D2")
            require(native.raw[address] == [(symbol(owner, "D0"), 18)] and
                    relocated_body(entries[symbol(target, "D0")],
                                   {symbol(target, "D1"): dtor - pc, "_ZdlPv": DELETE - pc})
                    == image.read(18), address)
        check_plt(native, image, imports)
    print(f"Verified {len(records)} requirement lifetime records including two partial bases")


if __name__ == "__main__":
    check()
