#pragma once
#include "GameCore/Definition/TerrainCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * TerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Terrains";
}
}
namespace GameCore::Definition {
inline const char * TerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AntiquityPriority, Appeal, DefenseModifier, Hills, Impassable, InfluenceCost, "
           "Mountain, MovementCost, Name, ShallowWater, SightModifier, SightThroughModifier, TerrainType, Water "
           "FROM Terrains ORDER BY rowid";
}
}
