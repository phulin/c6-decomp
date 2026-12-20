#include "GameCore/Definition/BarbarianTribeNameCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea5f0
const char * BarbarianTribeNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeNames";
}

// Linux XP2 RVA 0x21ea600
const char * BarbarianTribeNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumMilitary, NumScouts, PercentRangedUnits, RaidingBehaviorTree, RaidingBoldness, "
           "ScoutingBehaviorTree, TribeDisplayName, TribeNameType, TribeType, TurnsToWarriorSpawn FROM "
           "BarbarianTribeNames ORDER BY rowid";
}

} // namespace GameCore::Definition
