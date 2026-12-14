#include "GameCore/Definition/Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321e70
const char* Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join Strategy_YieldPriorities as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321e80
void Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::AssignProperty(
    Strategy_YieldPriority* row, const PseudoYield* value) {
    row->SetPseudoYieldReference(value);
}

} // namespace GameCore::Definition
