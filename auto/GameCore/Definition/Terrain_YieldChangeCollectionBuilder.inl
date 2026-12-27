#pragma once
#include "GameCore/Definition/Terrain_YieldChangeCollectionBuilder.hpp"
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
