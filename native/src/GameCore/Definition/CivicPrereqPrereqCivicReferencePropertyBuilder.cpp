#include "GameCore/Definition/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2289640
const char * CivicPrereqPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicPrereqs as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2289650
void CivicPrereqPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
