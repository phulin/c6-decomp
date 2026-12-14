"""Verify the XP2 team update calls and ownership of production and target vectors."""
from class_assembly import read_tsv
from effect_lifetimes import emitted
from inventory import ROOT, require
from special_members import Native
from tree_creation import ordered


def verify_native(native):
    folder = native.folder
    sizes = {r["owner"]: int(r["size"]) for r in read_tsv(folder / "classes.tsv")}
    for name, extent in (("Operation::OperationTeam", 0x118), ("UnitEfficiencyInfo", 0x168),
                         ("UnitProduction", 0x30), ("TargetList", 0x20), ("GrandStrategic", 0x500)):
        require(sizes["GameCore::AI::" + name] == extent, name)
    methods = {r["rva"]: (r["owner"], r["method"]) for r in read_tsv(folder / "methods.tsv")}
    for r in read_tsv(ROOT / "docs/functions/operation_team_tick.tsv"):
        owner = r["implementation"].replace("c6::initialization::Player", "GameCore::Player::Instance")
        require(methods[r["rva"]] == tuple(owner.rsplit("::", 1)), r["rva"])
    sites = {
        "0x211ff91": "0x21bde90", "0x212054d": "0x21bdec0", "0x21206e3": "0x21bdec0",
        "0x215eb48": "0x2148770", "0x215ebfd": "0x2148770", "0x215ec74": "0x1fe4760",
        "0x215ecb9": "0x21bfd00", "0x215ed0d": "0x1fe4760", "0x215ed7e": "0x21beea0",
        "0x2162df0": "0x215e420", "0x2162e1c": "0x2161420", "0x2162e98": "0x21604b0",
        "0x21a8cc4": "0x21a8ca0", "0x21a8ccd": "_ZdlPv",
    }
    actual = {r["site"]: r["target"] or r["external"]
              for r in read_tsv(folder.parent / "graph/direct.tsv") if r["site"] in sites}
    require(actual == sites, "XP2 team update and production dispatch")
    ordered(native.body("0x21beea0"), "::WeightedVector()", "UnitEfficiencyInfo,", "HasUnitAiType",
            "IsPriority", "GetResourceAccumulationPerTurn", "GetUnitResourceDemandPerTurn",
            "GetPowerResourceDemandPerTurn", "push_back", "::~Vector", "::~Vector", "::~Vector",
            "::~WeightedVector", "ret")
    ordered(native.body("0x21bdec0"), "add rdi,0x10", "::~Vector")
    ordered(native.body("0x1ff8680"), "add rdi,0x38", "::~Vector")
    for address in ("0x1ffb0c0", "0x2134660", "0x21c2090", "0x21c2b10"):
        ordered(native.body(address), "+0x2c", "+0x30", "+0x38", "DefaultInline", "0x160")


def verify_host():
    code = emitted([ROOT / "src/GameCore/AI" / (name + ".cpp") for name in
                    ("GrandStrategic", "UnitProduction", "UnitEfficiencyInfo", "TargetList",
                     "Operation/OperationTeam")], [])
    root = "_ZN8GameCore2AI"
    prod = root + "14UnitProduction"
    target = root + "10TargetList"
    owner = root + "14GrandStrategic"
    ordered(code[owner + "C1Ev"], prod + "C1Ev", prod + "D1Ev", "_Unwind_Resume")
    ordered(code[owner + "D1Ev"], prod + "D1Ev", "AutoArchiveD2Ev")
    ordered(code[prod + "D1Ev"], "UnitEfficiencyInfo")
    ordered(code[root + "18UnitEfficiencyInfoD1Ev"], "FixedPointT")
    ordered(code[target + "D0Ev"], target + "D1Ev", "_ZdlPv")
    ordered(code[target + "D1Ev"], "AiTarget")
    tick, = (ops for name, ops in code.items() if name.startswith(root + "9Operation13OperationTeam11UpdateUnitsE"))
    ordered(tick, "GetUnitProduction", "HasUnitTagHashes", "GetBestUnitWith", "_Unwind_Resume")


if __name__ == "__main__":
    verify_native(Native())
    verify_host()
    print("Verified operation team callers, selection, per-player scores and target lifetime")
