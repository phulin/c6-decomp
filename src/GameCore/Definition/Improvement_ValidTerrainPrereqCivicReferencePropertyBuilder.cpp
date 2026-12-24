#include "GameCore/Definition/Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298f30
const char * Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298f40
void Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
