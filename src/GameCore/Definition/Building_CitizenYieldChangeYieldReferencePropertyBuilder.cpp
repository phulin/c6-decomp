#include "GameCore/Definition/Building_CitizenYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/building_citizen_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287580
const char* Building_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_CitizenYieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22875b0
void Building_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(
    Building_CitizenYieldChange* row, const Yield* value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
