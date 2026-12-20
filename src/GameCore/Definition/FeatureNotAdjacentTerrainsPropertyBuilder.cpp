#include "GameCore/Definition/FeatureNotAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2293140
const char* FeatureNotAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Feature_NotAdjacentTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2293150
void FeatureNotAdjacentTerrainsPropertyBuilder::AssignProperty(
    Feature* row, TerrainReferenceCollection&& value) {
    row->SetNotAdjacentTerrains(std::move(value));
}

} // namespace GameCore::Definition
