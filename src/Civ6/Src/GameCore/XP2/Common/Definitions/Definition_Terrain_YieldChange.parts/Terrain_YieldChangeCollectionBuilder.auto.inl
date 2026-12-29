#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
namespace GameCore::Definition {
inline const char * Terrain_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Terrain_YieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Terrain_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TerrainType, YieldChange, YieldType FROM Terrain_YieldChanges ORDER BY rowid";
}
}
