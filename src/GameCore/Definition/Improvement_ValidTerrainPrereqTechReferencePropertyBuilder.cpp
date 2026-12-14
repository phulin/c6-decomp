#include "GameCore/Definition/Improvement_ValidTerrainPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement_valid_terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298f60
const char* Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298f70
void Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::AssignProperty(
    Improvement_ValidTerrain* row, const Technology* value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
