#include "GameCore/Definition/TerrainImprovementAdjacentTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322820
const char* TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentTerrains as T1 "
           "inner join Terrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322830
void TerrainImprovementAdjacentTerrainCollectionPropertyBuilder::AssignProperty(
    Terrain* row, Improvement_ValidAdjacentTerrainReferenceCollection&& value) {
    row->SetImprovementAdjacentTerrainCollection(std::move(value));
}

} // namespace GameCore::Definition
