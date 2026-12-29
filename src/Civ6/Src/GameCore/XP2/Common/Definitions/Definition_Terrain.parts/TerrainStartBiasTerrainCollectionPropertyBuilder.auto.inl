#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
namespace GameCore::Definition {
inline const char * TerrainStartBiasTerrainCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasTerrains as T1 "
           "inner join Terrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TerrainStartBiasTerrainCollectionPropertyBuilder::AssignProperty(Terrain * terrain, StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    terrain->SetStartBiasTerrainCollection(std::move(startBiasTerrainCollection));
}
}
