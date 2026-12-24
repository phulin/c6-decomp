#include "GameCore/Definition/PolicyPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Policy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229aac0
const char * PolicyPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Policies as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229aad0
void PolicyPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
