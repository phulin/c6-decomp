"""Check Linux XP2 factory lifetimes, scratch storage and one-use callers."""
from pathlib import Path
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from effect_lifetimes import emitted
from inventory import ROOT, require
from special_members import Native


def ordered(code, *names):
    it = iter(code)
    for name in names:
        require(any(name in op for op in it), f"missing or reordered {name}")


def verify_native(native):
    graph = native.folder.parent / "graph"
    factory = "GameCore::AI::BehaviorTree::Factory"
    slots = {r["slot"]: r["target"] for r in read_tsv(graph / "slots.tsv") if r["owner"] == factory}
    require(slots["0x0"] == "0x26e03b0" and slots["0x8"] == "0x26e0430" and
            slots["0x20"] == "0x26e0d10", "factory vtable")
    sites = {
        "0x26e0312": "0x26e0350", "0x26e0357": "0x2976d30", "0x26e0376": "0x26e4150",
        "0x26e039e": "0x2976d50", "0x26e041a": "0x26e4390", "0x26e0423": "0x2976d50",
        "0x26e0434": "0x26e03b0", "0x26e043d": "_ZdlPv",
        "0x26e0da3": "0x26b5c90", "0x26e0dbb": "_ZdaPv",
        "0x28273c9": "0x26e4bf0", "0x28273f2": "0x1fcce50", "0x2827403": "0x26b64b0",
        "0x282740b": "0x1fe4830", "0x1fdc0ce": "0x26e4bf0", "0x1fdc0fb": "0x26b64b0",
        "0x1fdc103": "0x1fe4830", "0x1fdc132": "0x1fcce50",
        "0x26e4bf3": "0x26e4ae0", "0x26e4c03": "0x26e5970", "0x26e4b76": "0x26e0de0",
    }
    actual = {r["site"]: r["target"] or r["external"] for r in read_tsv(graph / "direct.tsv")
              if r["site"] in sites}
    require(actual == sites, "XP2 direct transfers")
    require(native.body("0x2976d60") == ("ud2",) and native.body("0x2976de0") == ("ret",),
            "abstract deleting entry and base cleanup")
    ordered(native.body("0x2976dc0"), "mov QWORD PTR [rdi+0x8],0x0", "mov BYTE PTR [rdi+0x10],0x1")
    for rva, offsets in [("0x26e03b0", (0x3d0, 0x3c8, 0x3c0)), ("0x26e0d10", (0x3c0, 0x3c8, 0x3d0))]:
        ordered(native.body(rva), *(step for off in offsets for step in
                (f"+{off:#x}]", f"+{off:#x}],0x0", "IDatabaseUnknown::operator delete")))
    ordered(native.body("0x26e0d10"), "add rbx,0xfffffffffffffc58", "BehaviorTree::~BehaviorTree",
            "add rbx,0xfffffffffffffc58", "operator delete[]")
    ordered(native.body("0x26e0de0"), "call 26e18d0", "add rbp,0x18", "cmp rbx,0xfffffffffffffee0",
            "cmp r13,0x9", "lea rbx,[rsp+0x158]", "call 26e1900", "add rbx,0xffffffffffffffe8")
    # The formatted tree ID has a normal and an unwind destructor but is never
    # passed to the copy. The tree and owner are the original two arguments.
    ordered(native.body("0x26e4ae0"), "mov r12,rdx", "mov rbp,rsi", "BasicT()", "::Format(",
            "mov rdx,rbp", "mov rcx,r12", "Factory::CopyBehaviorTree", "::~BasicT()", "::~BasicT()")


def verify_host():
    with TemporaryDirectory() as tmp:
        probe = Path(tmp) / "callers.cpp"
        probe.write_text(f"""
#include "{ROOT}/src/GameCore/Game/Component/IInstance.cpp"
#include "{ROOT}/src/GameCore/AI/BehaviorTree/Factory.cpp"
#include "{ROOT}/src/GameCore/AI/BehaviorTree/Manager.cpp"
using F = GameCore::AI::BehaviorTree::Factory;
using B = GameCore::Game::Component::IInstance;
extern "C" void endFactory(F* f) {{ f->F::~F(); }}
extern "C" void deleteFactory(B* factory) {{ delete factory; }}
extern "C" F* createFactory() {{ return new F; }}
""")
        code = emitted([probe], [])
    base = "_ZN8GameCore4Game9Component9IInstance"
    factory = "_ZN8GameCore2AI12BehaviorTree7Factory"
    require(code[base + "D0Ev"] == ("ud2",), "abstract deleting entry")
    ordered(code[base + "C2Ev"], "CoreComponent", "IInstanceE")
    ordered(code[factory + "C1Ev"], base + "C2Ev", "7ManagerC1Ev", "unique_ptrIA_",
            "IDatabaseQuery1", "IDatabaseQuery1", "IDatabaseQuery1", base + "D2Ev", "_Unwind_Resume")
    ordered(code["createFactory"], "_Znwm", factory + "C1Ev", "_ZdlPv", "_Unwind_Resume")
    ordered(code["endFactory"], factory + "D1Ev")
    ordered(code["deleteFactory"], "mov rax,QWORD PTR [rdi]", "jmp QWORD PTR [rax+0x8]")
    ordered(code[factory + "D0Ev"], factory + "D1Ev", "jmp _ZdlPv")
    ordered(code[factory + "D1Ev"], "IDatabaseQuery1", "IDatabaseQuery1", "IDatabaseQuery1",
            "unique_ptrIA_", "7ManagerD1Ev", base + "D2Ev")
    ordered(code[factory + "5ResetEv"], "IDatabaseQuery1", "IDatabaseQuery1", "IDatabaseQuery1", "unique_ptrIA_")
    query, = (ops for n, ops in code.items() if n.startswith("_ZNKSt14default_deleteIN8Database15IDatabaseQuery1"))
    ordered(query, "IDatabaseUnknowndl")
    array, = (ops for n, ops in code.items() if n.startswith("_ZNKSt14default_deleteIA_N8GameCore2AI12BehaviorTree12BehaviorTree"))
    ordered(array, "BehaviorTreeD1Ev", "jne ", "jmp _ZdaPv")
    for phase in ("C2", "D2"):
        ops, = (body for name, body in code.items() if name.startswith("_ZNSt5arrayISt6vector") and
                "CopyBehaviorTree" in name and name.endswith("Lm12EE" + phase + "Ev"))
        require(sum("Mapping" in op and phase + "Ev" in op and "R_X86_64_PLT32" in op for op in ops) == 12,
                "scratch mapping vector count")
    wrapper, = (ops for name, ops in code.items() if name.startswith("_ZN8GameCore2AI12BehaviorTree7Manager24CreateOneUseBehaviorTree"))
    ordered(wrapper, "xor ecx,ecx", "CreateBehaviorTree", "test rax,rax", "je ", "MakeTemporary")


if __name__ == "__main__":
    verify_native(Native())
    verify_host()
    print("Verified XP2 factory ownership, typed delete callers, 12 scratch vectors and NPC call sites")
