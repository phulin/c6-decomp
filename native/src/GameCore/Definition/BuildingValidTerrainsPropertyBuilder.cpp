#include <utility>
#include "GameCore/Definition/BuildingValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2286670
const char * BuildingValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Building_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Buildings as T3 on T3.BuildingType = T2.BuildingType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22866b0
void BuildingValidTerrainsPropertyBuilder::AssignProperty(Building * building, TerrainReferenceCollection && validTerrains) {
    building->SetValidTerrains(std::move(validTerrains));
}

} // namespace GameCore::Definition
