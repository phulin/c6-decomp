#include "GameCore/Definition/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/policy_xp1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229ab50
const char* Policy_XP1MaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Policies_XP1 as T2 on T2.MaximumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229ab90
void Policy_XP1MaximumGameEraReferencePropertyBuilder::AssignProperty(
    Policy_XP1* row, const Era* value) {
    row->SetMaximumGameEraReference(value);
}

} // namespace GameCore::Definition
