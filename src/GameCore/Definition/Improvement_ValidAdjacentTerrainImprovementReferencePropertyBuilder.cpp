#include "GameCore/Definition/Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298cc0
const char* Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidAdjacentTerrains as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298cf0
void Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::AssignProperty(
    Improvement_ValidAdjacentTerrain* row, const Improvement* value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition
