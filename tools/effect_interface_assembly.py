"""Compare the effect interface and concrete effect lifetime to pinned XP2."""
import json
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


def functions(assembly):
    return {sym: tuple(" ".join(op.split()) for op in re.findall(r"^\s*[a-f0-9]+:\s+(.+)", code, re.M))
            for sym, code in re.findall(r"^0+ <(\w+)>:\n(.*?)(?:\n\n|\Z)", assembly, re.M | re.S)}


def verify_lifetime(native, slots, emitted, optimized, outlined):
    # XP2 uses libc++, the Linux check uses libstdc++. Compare the actual
    # calls at each member offset with inlining disabled for the second probe.
    prefix = "_ZN11GameEffects7Effects32GrantStrengthPerAdjacentUnitType"
    complete, deleting = slots[0x58], slots[0x60]
    require((complete, deleting) == ("0x24348b0", "0x24348e0") and
            native.raw[complete] == [(prefix + "D2Ev", 40)] and native.raw[deleting] == [(prefix + "D0Ev", 18)] and
            emitted[0x58] == prefix + "D2Ev" and emitted[0x60] == prefix + "D0Ev", "wrong destructor slots")
    with (native.folder / "types.jsonl").open() as records:
        layout = next(row for line in records if OWNER in line and (row := json.loads(line))["name"] == OWNER)
    require(layout["size"] == 72 and [(m["name"], m["offset"]) for m in layout["members"] if "offset" in m] ==
            [("m_pGameEffects", 8), ("m_ModifierId", 16), ("m_Owner", 40), ("m_iAmountPerType", 56),
             ("m_iCalculatedAmount", 60), ("m_eUnitType", 64)], "unexpected XP2 effect layout")

    def relocate(op):
        match = re.search(r" R_X86_64_\w+ (\w+)-0x4$", op)
        return op if not match else op.split()[0] + " " + match[1]

    host = tuple(map(relocate, outlined[prefix + "D1Ev"]))
    xp2 = native.body(complete)
    save = ("push rbx", "mov rbx,rdi")
    tail = ("add rbx,0x10", "mov rdi,rbx", "pop rbx")
    require(xp2 == save + (f"mov rax,QWORD PTR [rip+0x16d5ba5] # 3b0a460 <vtable for {OWNER}+0xc10b8>",
                          "add rax,0x10", "mov QWORD PTR [rbx],rax", "lea rdi,[rbx+0x28]",
                          "call 1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>") +
            tail + ("jmp 1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, "
                    "std::__1::allocator<char> >::~basic_string()@plt>",), "XP2 complete cleanup changed")
    require(host == save + ("mov " + TABLE, "add rax,0x10", "mov QWORD PTR [rdi],rax", "add rdi,0x30",
                           "call _ZNSt12__shared_ptrIN11GameEffects15IModifierObjectELN9__gnu_cxx12_Lock_policyE2EED2Ev") +
            tail + ("jmp _ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEED2Ev",), "host cleanup changed")

    destroy = f"1e8dd10 <{OWNER}::~GrantStrengthPerAdjacentUnitType()@plt>"
    restore = ("mov rdi,rbx", "pop rbx")
    require(native.body(deleting) == save + ("call " + destroy,) + restore + ("jmp 1e79f60 <operator delete(void*)@plt>",)
            and tuple(map(relocate, outlined[prefix + "D0Ev"])) ==
            save + ("call " + prefix + "D1Ev",) + restore + ("jmp _ZdlPv",), "wrong deleting destructor")
    # Compare the factory product's final shared release and a separate delete expression.
    dispose = [body for name, body in optimized.items()
               if "32GrantStrengthPerAdjacentUnitType" in name and name.endswith("10_M_disposeEv")]
    require(native.body("0x24ef430") == ("add rdi,0x18", "jmp " + destroy) and
            dispose == [("mov rax,QWORD PTR [rdi+0x10]", "add rdi,0x10", "jmp QWORD PTR [rax+0x58]")],
            "shared release must run the complete destructor")
    require(optimized["initialize_effect"] == ("mov rax,QWORD PTR [rdi]", "mov rax,QWORD PTR [rax]", "jmp rax") and
            optimized["apply_effect"] == ("mov rax,QWORD PTR [rdi]", "mov rax,QWORD PTR [rax+0x28]", "jmp rax"),
            "unexpected initialization or application dispatch")
    require(optimized["delete_effect"] == ("test rdi,rdi", "je b <delete_effect+0xb>", "mov rax,QWORD PTR [rdi]",
                                           "jmp QWORD PTR [rax+0x60]", "ret"), "wrong delete dispatch")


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
              f"using T = {OWNER};", f"using I = {BASE};",
              'extern "C" bool initialize_effect(I* e, const GameEffects::EffectParameters& p) { return e->Initialize(p); }',
              'extern "C" bool apply_effect(I* e, const GameEffects::ModifierObjectReference& s, int i) { return e->Apply(s, i); }',
              'extern "C" void delete_effect(T* effect) { delete effect; }']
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

        def compile_effect(*flags):
            subprocess.run(["clang++-18", "-std=c++20", "-O2", "-ffunction-sections", "-fdata-sections",
                            *flags, *eastl_flags(), "-I", ROOT / "src", "-I", ROOT / "include",
                            "-x", "c++", "-c", "-o", path, "-"], input="\n".join(source), text=True, check=True)
            return functions(objdump(path, "-drw", "-Mintel", "--no-show-raw-insn"))

        outlined = compile_effect("-fPIC", "-fno-inline")
        # GNU objdump labels the shared D1/D2 entry with the complete alias.
        aliases = re.findall(r" F (\.text\.\w+)\s+\w+ (\w+GrantStrengthPerAdjacentUnitTypeD[12]Ev)$",
                             objdump(path, "-t"), re.M)
        require(len(aliases) == 2 and aliases[0][0] == aliases[1][0], "D1/D2 aliases diverged")
        bodies = compile_effect()
        relocations = objdump(path, "-r", "-j", ".data.rel.ro." + TABLE)
    emitted = {int(off, 16) - 16: sym for off, sym in
               re.findall(r"^([0-9a-f]+) R_X86_64_64 +(_ZN\w+)$", relocations, re.M)}
    require(emitted.keys() == slots[OWNER].keys(), "missing or adjusted derived entry")
    verify_lifetime(native, slots[OWNER], emitted, bodies, outlined)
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
    print("11 effect slots, 8 stateless overrides, both destructors and caller checks passed.")


if __name__ == "__main__":
    verify(Native())
