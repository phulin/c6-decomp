#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidAdjacentTerrains";
}
}
namespace GameCore::Definition {
inline const char * Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, TerrainType FROM Improvement_ValidAdjacentTerrains ORDER BY rowid";
}
}
