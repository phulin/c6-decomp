#pragma once
#include "GameCore/Definition/TerrainImprovementAdjacentTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Terrain.hpp"
namespace GameCore::Definition {
inline const char * TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentTerrains as T1 "
           "inner join Terrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::AssignProperty(Terrain * terrain, Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    terrain->SetImprovementAdjacentTerrainCollection(std::move(improvementAdjacentTerrainCollection));
}
}
