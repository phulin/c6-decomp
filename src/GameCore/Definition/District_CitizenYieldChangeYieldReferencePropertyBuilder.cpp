#include "GameCore/Definition/District_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district_citizen_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fb80
const char* District_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join District_CitizenYieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228fb90
void District_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(
    District_CitizenYieldChange* row, const Yield* value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
