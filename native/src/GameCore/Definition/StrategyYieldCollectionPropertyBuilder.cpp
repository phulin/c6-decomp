#include <utility>
#include "GameCore/Definition/StrategyYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321ac0
const char * StrategyYieldCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategy_YieldPriorities as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2321b50
void StrategyYieldCollectionPropertyBuilder::AssignProperty(Strategy * strategy, Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    strategy->SetYieldCollection(std::move(yieldCollection));
}

} // namespace GameCore::Definition
