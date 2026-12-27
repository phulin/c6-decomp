#include "GameCore/Definition/Improvement_ValidTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298ed0
const char * Improvement_ValidTerrainImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298f10
void Improvement_ValidTerrainImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition
