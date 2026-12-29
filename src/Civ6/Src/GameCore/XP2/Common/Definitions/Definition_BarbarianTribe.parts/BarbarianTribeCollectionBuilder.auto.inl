#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
namespace GameCore::Definition {
inline const char * BarbarianTribeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribes";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CityAttackBoldness, CityAttackOperation, DefenderTag, IsCoastal, MeleeTag, Name, "
           "PercentRangedUnits, RaidingBehaviorTree, RaidingBoldness, RangedTag, RequiredResource, "
           "ResourceRange, ScoutingBehaviorTree, ScoutTag, SiegeTag, SupportTag, TribeType, TurnsToWarriorSpawn "
           "FROM BarbarianTribes ORDER BY rowid";
}
}
