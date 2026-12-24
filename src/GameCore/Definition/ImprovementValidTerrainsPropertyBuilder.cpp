#include <utility>
#include "GameCore/Definition/ImprovementValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298600
const char * ImprovementValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Improvements as T3 on T3.ImprovementType = T2.ImprovementType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2298610
void ImprovementValidTerrainsPropertyBuilder::AssignProperty(Improvement * improvement, TerrainReferenceCollection && validTerrains) {
    improvement->SetValidTerrains(std::move(validTerrains));
}

} // namespace GameCore::Definition
