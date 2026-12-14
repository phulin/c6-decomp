"""Compare the effect interface and eight stateless overrides to pinned XP2."""
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, eastl_flags, objdump

BASE = "GameEffects::IModifierEffect"
OWNER = "GameEffects::Effects::GrantStrengthPerAdjacentUnitType"
TABLE = "_ZTVN11GameEffects7Effects32GrantStrengthPerAdjacentUnitTypeE"
# Vtable byte offset, RVA, expression arguments and the complete native instruction stream.
LEAVES = {
    8: ("0x236d3e0", "id", ("ret",)),
    16: ("0x236d3f0", "id", ("ret",)),
    24: ("0x236d400", "id", ("ret",)),
    32: ("0x236d410", "id", ("ret",)),
    48: ("0x236d6a0", "subject, id", ("mov al,0x1", "ret")),
    56: ("0x24348a0", "", ("mov al,0x1", "ret")),
    72: ("0x236d6e0", "name, {}, id, number", ("xor eax,eax", "ret")),
    80: ("0x236d6f0", "name, {}, id, value", ("xor eax,eax", "ret")),
}


def verify(native):
    records = {r["rva"]: r["implementation"] for r in read_tsv(ROOT / "docs/functions/game_effects_factories.tsv")
               if r["test"] == "tools/effect_interface_assembly.py verify"}
    require(set(records) == {value[0] for value in LEAVES.values()}, "unexpected effect verification records")
    rows = list(read_tsv(native.folder / "methods.tsv"))
    pure = [r["method"] for r in rows if r["owner"] == BASE and r["declaration"].endswith(" = 0;")]
    methods = {r["rva"]: r for r in rows if r["owner"] == OWNER and r["rva"]}
    slots = {BASE: {}, OWNER: {}}
    for row in read_tsv(native.folder.parent / "graph/slots.tsv"):
        if row["owner"] in slots:
            table = slots[row["owner"]]
            offset = int(row["slot"], 16)
            require(row["subobject"] == "0" and offset not in table, "unexpected this adjustment")
            table[offset] = row["target"] or row["external"]
    require(len(pure) == 11 and slots[BASE] == dict.fromkeys(range(0, 88, 8), "__cxa_pure_virtual"),
            "wrong abstract interface")
    require(set(slots[OWNER]) == set(range(0, 104, 8)), "wrong derived vtable")
    source = ['#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.cpp"',
              f"using T = {OWNER};", f"using I = {BASE};"]
    for slot, (address, args, expected) in LEAVES.items():
        name = pure[slot // 8]
        require(slots[OWNER][slot] == address and methods[address]["method"] == name and
                records[address] == f"{OWNER}::{name}" and native.body(address) == expected,
                f"{address}: XP2 override changed")
        require(len(native.raw[address]) == 1 and native.raw[address][0][1] == (1 if expected == ("ret",) else 3),
                f"{address}: ambiguous entry or wrong ELF size")
        for kind, target, qual in (("direct", "T", "T::"), ("dispatch", "I", "")):
            source.append(f'''extern "C" {"void" if expected == ("ret",) else "bool"} {kind}_{slot}({target}* self, int id,
                const GameEffects::ModifierObjectReference& subject, const std::string& name,
                GameCore::FixedPoint& number, std::string& value) {{
                    return self->{qual}{name}({args});
                }}''')
    with TemporaryDirectory() as directory:
        path = Path(directory) / "effect.o"
        subprocess.run(["clang++-18", "-std=c++20", "-O2", "-ffunction-sections", "-fdata-sections",
                        *eastl_flags(), "-I", ROOT / "src", "-I", ROOT / "include", "-x", "c++", "-c", "-o", path, "-"],
                       input="\n".join(source), text=True, check=True)
        relocations = objdump(path, "-r", "-j", ".data.rel.ro." + TABLE)
        assembly = objdump(path, "-drw", "-Mintel", "--no-show-raw-insn")
    emitted = {int(off, 16) - 16: sym for off, sym in
               re.findall(r"^([0-9a-f]+) R_X86_64_64 +(_ZN\w+)$", relocations, re.M)}
    require(emitted.keys() == slots[OWNER].keys(), "missing or adjusted derived entry")
    bodies = {sym: tuple(" ".join(op.split()) for op in re.findall(r"^\s*[a-f0-9]+:\s+(.+)", code, re.M))
              for sym, code in re.findall(r"^0+ <(\w+)>:\n(.*?)(?:\n\n|\Z)", assembly, re.M | re.S)}
    for index, name in enumerate(pure):
        slot = index * 8
        symbol = emitted[slot]
        address = slots[OWNER][slot]
        require(methods[address]["method"] == name and f"{len(name)}{name}E" in symbol,
                f"{slot:#x}: mismatched override")
        if name == "GetMetaDataValue":
            require(("FixedPoint" in symbol) == ("FixedPoint" in methods[address]["declaration"]),
                    f"{slot:#x}: metadata overload mismatch")
        if slot in LEAVES:
            expected = LEAVES[slot][2]
            require(bodies[symbol] == bodies[f"direct_{slot}"] == expected, f"{address}: leaf changed")
            code = bodies[f"dispatch_{slot}"]
            if slot < 48:
                dispatch = ("mov rax,QWORD PTR [rdi]", f"mov rax,QWORD PTR [rax+{slot:#x}]", "jmp rax")
            elif slot == 48:
                dispatch = ("mov eax,esi", "mov rcx,QWORD PTR [rdi]", "mov rcx,QWORD PTR [rcx+0x30]",
                            "mov rsi,rdx", "mov edx,eax", "jmp rcx")
            elif slot == 56:
                dispatch = ("mov rax,QWORD PTR [rdi]", "jmp QWORD PTR [rax+0x38]")
            else:
                # Stop at dispatch. Later branches release the by-value subject in the host STL.
                code = code[:next(i for i, op in enumerate(code) if op.startswith("call ")) + 1]
                dispatch = ("push rbp", "push rbx", "sub rsp,0x18")
                if slot == 80:
                    dispatch += ("mov r8,r9",)
                dispatch += ("mov eax,esi", "xorps xmm0,xmm0", "movaps XMMWORD PTR [rsp],xmm0",
                             "mov r9,QWORD PTR [rdi]", "mov rdx,rsp", "mov rsi,rcx", "mov ecx,eax",
                             f"call QWORD PTR [r9+{slot:#x}]")
            require(code == dispatch, f"{address}: unexpected interface caller {code}")
    print("11 effect interface slots and 8 stateless XP2 overrides with direct and virtual callers passed.")


if __name__ == "__main__":
    verify(Native())
