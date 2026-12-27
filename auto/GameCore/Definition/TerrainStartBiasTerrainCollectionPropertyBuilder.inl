#pragma once
#include "GameCore/Definition/TerrainStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Terrain.hpp"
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
