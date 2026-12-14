#include "GameCore/Definition/DiplomaticActionTargetPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/diplomatic_action.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228bcb0
const char* DiplomaticActionTargetPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join DiplomaticActions as T2 on T2.TargetPrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228bcc0
void DiplomaticActionTargetPrereqTechReferencePropertyBuilder::AssignProperty(
    DiplomaticAction* row, const Technology* value) {
    row->SetTargetPrereqTechReference(value);
}

} // namespace GameCore::Definition
