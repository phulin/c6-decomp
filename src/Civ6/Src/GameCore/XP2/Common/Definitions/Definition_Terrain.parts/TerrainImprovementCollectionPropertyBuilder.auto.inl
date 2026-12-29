#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
namespace GameCore::Definition {
inline const char * TerrainImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidTerrains as T1 "
           "inner join Terrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TerrainImprovementCollectionPropertyBuilder::AssignProperty(Terrain * terrain, Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    terrain->SetImprovementCollection(std::move(improvementCollection));
}
}
