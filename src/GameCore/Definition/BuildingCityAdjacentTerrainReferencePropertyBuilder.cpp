#include "GameCore/Definition/BuildingCityAdjacentTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22849e0
const char * BuildingCityAdjacentTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Buildings as T2 on T2.CityAdjacentTerrain = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22849f0
void BuildingCityAdjacentTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Terrain * value) {
    row->SetCityAdjacentTerrainReference(value);
}

} // namespace GameCore::Definition
