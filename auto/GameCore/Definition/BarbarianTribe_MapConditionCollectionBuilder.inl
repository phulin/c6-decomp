#pragma once
#include "GameCore/Definition/BarbarianTribe_MapConditionCollectionBuilder.hpp"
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
