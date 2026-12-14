"""Estimate additional NPC policy work by native subsystem, without assuming all AI."""
from collections import Counter
import re

from graph import read, table

# Shared execution and decision services. The operation layer is charged
# to barbarians first, even though minor civilizations may reuse it.
COMMON = set("Control Targets TargetList Tactical TacticalUnit MoveList InfluenceMap UnitInfluenceJob".split())
BARB = set("Operation BarbarianKnowledge".split())
MINOR = set("CityBuild CityManager CityPlanner UnitProduction Homeland HomelandUnit CityKnowledge CityPlotEvaluation".split())
SUPPORT = set("GlobalAi Lists ValueManager Military MilitaryDefense Planning Economic CivKnowledge ArmyKnowledge WarKnowledge UnitEfficiencyManager UnitEfficiencyInfo Diplomatic Research".split())
TREE = set("""Manager BehaviorTree Factory Blackboard DataEntry StringTable NodeData
BehaviorTreeControlCallbacks SequenceNode ConcurrentNode PriorityNode TurnLimitDecorator
DifficultyDecorator DecodeTriggerNode NotifyOwnerNode""".split())
SKIP = re.compile(r"^(?:~|Log|Debug|Serialize|Read$|Write$|InitArchive|InitializeArchive|InitializePostLoad|GetMetaData|operator)")


def group(symbol):
    head = symbol.partition("(")[0]
    if not head.startswith("GameCore::AI::") or any(c in head for c in "< $"):
        return
    parts = head.split("::")[2:]
    if len(parts) < 2 or SKIP.match(parts[-1]) or parts[-1] == parts[-2]:
        return
    owner = parts[0]
    if owner == "BehaviorTree" and len(parts) > 2:
        if parts[1] in TREE:
            return "shared"
        if parts[1].startswith(("Barbarian", "Operation", "MoveUnit", "ProtectUnit", "MakeFormation", "RecruitUnits")):
            return "barbarian"
        if parts[1].startswith(("UpgradeUnits", "BuildProduction", "CityAttackUnits", "BuildImprovement", "ChooseImprovement")):
            return "minor"
    if owner in COMMON:
        return "shared"
    if owner in BARB:
        return "barbarian"
    if owner in MINOR:
        return "minor"
    if owner in SUPPORT:
        return "possible-support"


if __name__ == "__main__":
    rows = [(g, r["rva"], int(r["bytes"]), r["symbol"]) for r in read("scope")
            if r["status"] == "absent" and r["reason"] == "policy" and (g := group(r["symbol"]))]
    table("npc_policy", "group rva bytes symbol", sorted(rows))
    for cutoff in (0, 16, 64):
        print("over", cutoff, Counter(g for g, _, size, _ in rows if size > cutoff))
    print("bytes", sum(size for g, _, size, _ in rows if g != "possible-support"))
    print("non-closure", Counter(g for g, _, _, name in rows if "$" not in name))
    print("total bytes", sum(size for _, _, size, _ in rows))
    print("implemented bytes", sum(int(r["bytes"]) for r in read("scope") if r["status"] == "implemented"))
    core = {a for g, a, _, _ in rows if g != "possible-support"}
    support = {a for g, a, _, _ in rows if g == "possible-support"}
    direct = {r["target"] for r in read("direct") if r["source"] in core}
    print("support called directly from core", len(support & direct))
