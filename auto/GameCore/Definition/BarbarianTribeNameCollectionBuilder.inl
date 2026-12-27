#pragma once
#include "GameCore/Definition/BarbarianTribeNameCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * BarbarianTribeNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeNames";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumMilitary, NumScouts, PercentRangedUnits, RaidingBehaviorTree, RaidingBoldness, "
           "ScoutingBehaviorTree, TribeDisplayName, TribeNameType, TribeType, TurnsToWarriorSpawn FROM "
           "BarbarianTribeNames ORDER BY rowid";
}
}
