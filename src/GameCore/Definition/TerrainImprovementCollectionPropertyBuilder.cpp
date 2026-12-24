#include <utility>
#include "GameCore/Definition/TerrainImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322850
const char * TerrainImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidTerrains as T1 "
           "inner join Terrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23228e0
void TerrainImprovementCollectionPropertyBuilder::AssignProperty(Terrain * terrain, Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    terrain->SetImprovementCollection(std::move(improvementCollection));
}

} // namespace GameCore::Definition
