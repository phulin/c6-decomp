#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_MapConditions";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, Invert, MapConditionSetType, Range, ResourceType, TerrainType FROM "
           "BarbarianTribe_MapConditions ORDER BY rowid";
}
}
