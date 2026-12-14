#include "GameCore/Definition/DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/diplomatic_action.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228bbd0
const char* DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join DiplomaticActions as T2 on T2.InitiatorObsoleteCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228bc00
void DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::AssignProperty(
    DiplomaticAction* row, const Civic* value) {
    row->SetInitiatorObsoleteCivicReference(value);
}

} // namespace GameCore::Definition
