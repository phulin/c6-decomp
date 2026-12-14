#include "GameCore/Definition/Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298d10
const char* Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Improvement_ValidAdjacentTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298d20
void Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::AssignProperty(
    Improvement_ValidAdjacentTerrain* row, const Terrain* value) {
    row->SetTerrainReference(value);
}

} // namespace GameCore::Definition
