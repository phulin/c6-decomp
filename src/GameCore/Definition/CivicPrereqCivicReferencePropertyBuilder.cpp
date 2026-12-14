#include "GameCore/Definition/CivicPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/civic_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22895f0
const char* CivicPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicPrereqs as T2 on T2.Civic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2289620
void CivicPrereqCivicReferencePropertyBuilder::AssignProperty(
    CivicPrereq* row, const Civic* value) {
    row->SetCivicReference(value);
}

} // namespace GameCore::Definition
