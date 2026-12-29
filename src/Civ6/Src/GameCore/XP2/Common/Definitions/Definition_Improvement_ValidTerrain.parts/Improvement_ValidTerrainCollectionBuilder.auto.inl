#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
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
