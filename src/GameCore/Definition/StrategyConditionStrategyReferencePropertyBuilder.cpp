#include "GameCore/Definition/StrategyConditionStrategyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321e40
const char* StrategyConditionStrategyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategies as T1 "
           "inner join StrategyConditions as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321e50
void StrategyConditionStrategyReferencePropertyBuilder::AssignProperty(
    StrategyCondition* row, const Strategy* value) {
    row->SetStrategyReference(value);
}

} // namespace GameCore::Definition
