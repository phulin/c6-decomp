#pragma once
#include "GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidTerrains";
}
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, PrereqCivic, PrereqTech, TerrainType FROM Improvement_ValidTerrains "
           "ORDER BY rowid";
}
}
