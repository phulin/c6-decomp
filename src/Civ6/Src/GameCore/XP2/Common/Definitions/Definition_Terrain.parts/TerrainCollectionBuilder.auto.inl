#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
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
