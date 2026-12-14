#include "GameCore/Definition/GreatWork_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/great_work_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22969f0
const char* GreatWork_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join GreatWork_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296a20
void GreatWork_YieldChangeYieldReferencePropertyBuilder::AssignProperty(
    GreatWork_YieldChange* row, const Yield* value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
