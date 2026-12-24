#include "GameCore/Definition/Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298cc0
const char * Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidAdjacentTerrains as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298cf0
void Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition
