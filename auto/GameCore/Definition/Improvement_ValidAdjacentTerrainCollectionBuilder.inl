#pragma once
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"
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
