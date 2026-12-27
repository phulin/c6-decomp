#pragma once
#include "GameCore/Definition/Adjacency_YieldChangeTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Terrain.hpp"
namespace GameCore::Definition {
inline const char * Adjacency_YieldChangeTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.AdjacentTerrain = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChangeTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Terrain * value) {
    row->SetTerrainReference(value);
}
}
