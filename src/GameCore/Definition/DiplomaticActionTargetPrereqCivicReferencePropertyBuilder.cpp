#include "GameCore/Definition/DiplomaticActionTargetPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/diplomatic_action.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228bc80
const char* DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join DiplomaticActions as T2 on T2.TargetPrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228bc90
void DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::AssignProperty(
    DiplomaticAction* row, const Civic* value) {
    row->SetTargetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
