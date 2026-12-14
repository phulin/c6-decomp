#include "GameCore/Definition/Adjacent_AppealYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/adjacent_appeal_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282210
const char* Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Adjacent_AppealYieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2282250
void Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::AssignProperty(
    Adjacent_AppealYieldChange* row, const Yield* value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
