#include "GameCore/Definition/FeatureAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2292a10
const char* FeatureAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Feature_AdjacentTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2292a20
void FeatureAdjacentTerrainsPropertyBuilder::AssignProperty(
    Feature* row, TerrainReferenceCollection&& value) {
    row->SetAdjacentTerrains(std::move(value));
}

} // namespace GameCore::Definition
