#include <utility>
#include "GameCore/Definition/DistrictValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f960
const char * DistrictValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join District_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Districts as T3 on T3.DistrictType = T2.DistrictType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228f970
void DistrictValidTerrainsPropertyBuilder::AssignProperty(District * district, TerrainReferenceCollection && validTerrains) {
    district->SetValidTerrains(std::move(validTerrains));
}

} // namespace GameCore::Definition
