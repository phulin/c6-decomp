#pragma once
#include "GameCore/Definition/BuildingCityAdjacentTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Terrain.hpp"
namespace GameCore::Definition {
inline const char * BuildingCityAdjacentTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Buildings as T2 on T2.CityAdjacentTerrain = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingCityAdjacentTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Terrain * value) {
    row->SetCityAdjacentTerrainReference(value);
}
}
