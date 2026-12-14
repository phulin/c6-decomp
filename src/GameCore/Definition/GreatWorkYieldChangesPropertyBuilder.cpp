#include "GameCore/Definition/GreatWorkYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/great_work.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296500
const char* GreatWorkYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWork_YieldChanges as T1 "
           "inner join GreatWorks as T2 on T2.GreatWorkType = T1.GreatWorkType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2296590
void GreatWorkYieldChangesPropertyBuilder::AssignProperty(
    GreatWork* row, GreatWork_YieldChangeReferenceCollection&& value) {
    row->SetYieldChanges(std::move(value));
}

} // namespace GameCore::Definition
