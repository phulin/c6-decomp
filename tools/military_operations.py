"""Verify XP2 military ownership and NPC operation call boundaries."""
from pathlib import Path
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from effect_lifetimes import emitted
from inventory import ROOT, require
from special_members import Native
from tree_creation import ordered


def verify_native(native):
    graph = native.folder.parent / "graph"
    owner = "GameCore::AI::Military"
    evaluator = "GameCore::AI::Operation::OperationEvaluator"
    types = {r["owner"]: int(r["size"]) for r in read_tsv(native.folder / "classes.tsv")}
    require(types[owner] == 0x688 and types[evaluator] == 0x70, "XP2 owner sizes")
    methods = {r["rva"]: (r["owner"], r["method"]) for r in read_tsv(native.folder / "methods.tsv")}
    for row in read_tsv(ROOT / "docs/functions/military_operations.tsv"):
        require(methods[row["rva"]] == tuple(row["implementation"].rsplit("::", 1)), row["rva"])
    slots = {r["slot"]: r["target"] for r in read_tsv(graph / "slots.tsv") if r["owner"] == evaluator}
    require(slots == {"0x0": "0x216fe90", "0x8": "0x216fea0", "0x10": "0x216ff40"}, "evaluator dispatch")
    sites = {
        "0x2146b03": "0x214e210", "0x2146b17": "0x214e240",
        "0x21478eb": "0x2162240", "0x214790a": "0x214e920",
        "0x2147b1d": "0x214eb40", "0x2147c0c": "0x214ebd0", "0x2147c81": "0x2162370",
        "0x2147e21": "0x2162370", "0x214915a": "0x21626b0", "0x2149169": "0x2162b20",
        "0x214941f": "0x2163380", "0x214980c": "0x214ed50", "0x2149939": "0x21626b0",
        "0x2149948": "0x2162b20", "0x21499d6": "0x2147d40", "0x2149a03": "0x26e4c70",
        "0x2149a48": "0x1fcce50", "0x2149a66": "0x1fe4d20",
        "0x2147cf2": "0x216ff20", "0x2147d08": "0x2163380", "0x2147d10": "0x2163230",
        "0x2147d22": "0x214ed50", "0x2148717": "0x214eef0", "0x2148724": "0x214ef60",
        "0x214875f": "0x214ed50", "0x214ebf1": "0x2150b30", "0x214ecef": "0x21618e0",
        "0x214eda4": "0x2162060", "0x26e4c40": "0x21486f0",
        "0x2830ce8": "0x2147a50", "0x2830e6f": "0x2147a50", "0x294cca1": "0x2147a50",
        "0x1fdb70b": "0x2147a50", "0x1fdb747": "0x2162610", "0x1fdb74f": "0x1fcceb0",
        "0x1fdb785": "0x26e4c70", "0x1fdb7c3": "0x20008a0", "0x1fdb803": "0x1fe4d20",
        "0x1fdb816": "0x21cf260", "0x1fdb82d": "0x1fe4d30", "0x1fdb83b": "0x1fe4d40",
    }
    actual = {r["site"]: r["target"] for r in read_tsv(graph / "direct.tsv") if r["site"] in sites}
    require(actual == sites, "XP2 NPC military call targets")
    ordered(native.body("0x2146900"), "Handle::Handle", "OperationDef,", "RecycledIDContainer",
            "OperationEvaluator,", "MilitaryDefense,", "0xffffffff", "ret")
    ordered(native.body("0x2147540"), "MilitaryDefense,", "OperationEvaluator,", "RecycledIDContainer",
            "OperationDef,", "Handle::~Handle", "FAutoArchive::~FAutoArchive")
    ordered(native.body("0x2147a50"), "imul ecx", "jge ", "mov r8d,0xffffffff", "Operation::Initialize",
            "add DWORD PTR [rax],0x1", "SetBackupTargetSearch", "call QWORD PTR [rax+0x10]",
            "Operation::SetBackupTarget", "SwitchToBackupTarget", "::Remove(")


def verify_host():
    with TemporaryDirectory() as folder:
        probe = Path(folder) / "military.cpp"
        probe.write_text(f"""
#include "{ROOT}/src/GameCore/AI/Military.cpp"
#include "{ROOT}/src/GameCore/AI/Operation/OperationEvaluator.cpp"
using M = GameCore::AI::Military;
using E = GameCore::AI::Operation::OperationEvaluator;
extern "C" M* createMilitary() {{ return new M; }}
extern "C" void deleteMilitary(M* m) {{ delete m; }}
extern "C" void deleteEvaluator(E* e) {{ delete e; }}
extern "C" void* startMilitary(M* m, unsigned hash) {{ return m->StartMilitaryOperation(hash, {{6, 6}}, true); }}
""")
        code = emitted([probe], [])
    military = "_ZN8GameCore2AI8Military"
    evaluator = "_ZN8GameCore2AI9Operation18OperationEvaluator"
    ordered(code["createMilitary"], "_Znwm", military + "C1Ev", "_ZdlPv", "_Unwind_Resume")
    ordered(code["deleteMilitary"], military + "D1Ev", "_ZdlPv")
    ordered(code["deleteEvaluator"], "jmp QWORD PTR [rax+0x8]")
    ordered(code[evaluator + "D0Ev"], evaluator + "D1Ev", "_ZdlPv")
    ctor, dtor = code[military + "C1Ev"], code[military + "D1Ev"]
    require(sum("AutoArchive8Register" in op for op in ctor) == 25, "military registrations")
    require(sum("HandleC1Ev" in op for op in ctor) == sum("HandleD1Ev" in op for op in dtor) == 7,
            "military signal lifetimes")
    ordered(ctor, "OperationDef", "ActiveOperationsC", "OperationEvaluator", "MilitaryDefense")
    ordered(dtor, "MilitaryDefense", "OperationEvaluator", "ActiveOperationsD", "OperationDef", "AutoArchiveD")
    start, = (name for name in code if name.startswith(military + "22StartMilitaryOperationEj"))
    ordered(code["startMilitary"], start)
    ordered(code[start], "IsHuman", "NumMajorCivWars", "GetPlot", "GetOwner", "GetRunningOperation",
            "ActiveOperations4Find", "GetOp", "GetEnemy", "IsValid", "ActiveOperations3Add", "GetTarget",
            "GetRally", "Operation10Initialize", "GetTargetPoint", "GetCombatStrength", "SetBackupTargetSearch",
            "call QWORD PTR [rax+0x10]", "SetBackupTarget", "SwitchToBackupTarget", "ActiveOperations6Remove")
    ordered(code[military + "12EndOperationEj"], "GetOperation", "GetOpDef", "ActiveOperations6Remove")


if __name__ == "__main__":
    verify_native(Native())
    verify_host()
    print("Verified XP2 military ownership, evaluator dispatch, NPC callers and operation retirement")
