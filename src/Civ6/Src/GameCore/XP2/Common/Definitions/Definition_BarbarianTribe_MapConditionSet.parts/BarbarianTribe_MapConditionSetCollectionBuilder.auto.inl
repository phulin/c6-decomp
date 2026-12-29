#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapConditionSetCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_MapConditionSets";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapConditionSetCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MapConditionSetType, Priority, Test, TribeType FROM BarbarianTribe_MapConditionSets "
           "ORDER BY rowid";
}
}
