#include "GameCore/Definition/Route_XP2PrereqTechReferencePropertyBuilder.hpp"
#include "c6/builder/builder_operations.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320ac0
const char* Route_XP2PrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Routes_XP2 as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320ae0
void Route_XP2PrereqTechReferencePropertyBuilder::AssignProperty(
    Route_XP2* row, const Technology* value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
