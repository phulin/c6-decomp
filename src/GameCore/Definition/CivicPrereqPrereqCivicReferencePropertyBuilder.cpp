#include "GameCore/Definition/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/civic_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2289640
const char* CivicPrereqPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicPrereqs as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2289650
void CivicPrereqPrereqCivicReferencePropertyBuilder::AssignProperty(
    CivicPrereq* row, const Civic* value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
