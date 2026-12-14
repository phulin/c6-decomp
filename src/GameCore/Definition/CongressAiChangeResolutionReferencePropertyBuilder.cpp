#include "GameCore/Definition/CongressAiChangeResolutionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228bb70
const char* CongressAiChangeResolutionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resolutions as T1 "
           "inner join CongressAiChanges as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228bb80
void CongressAiChangeResolutionReferencePropertyBuilder::AssignProperty(
    CongressAiChange* row, const Resolution* value) {
    row->SetResolutionReference(value);
}

} // namespace GameCore::Definition
