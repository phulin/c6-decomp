#include <utility>
#include "GameCore/Definition/FeatureValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2293580
const char * FeatureValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Feature_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2293590
void FeatureValidTerrainsPropertyBuilder::AssignProperty(Feature * feature, TerrainReferenceCollection && validTerrains) {
    feature->SetValidTerrains(std::move(validTerrains));
}

} // namespace GameCore::Definition
