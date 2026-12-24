#include <utility>
#include "GameCore/Definition/StrategyPriorityCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23216b0
const char * StrategyPriorityCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategy_Priorities as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2321740
void StrategyPriorityCollectionPropertyBuilder::AssignProperty(Strategy * strategy, Strategy_PriorityReferenceCollection && priorityCollection) {
    strategy->SetPriorityCollection(std::move(priorityCollection));
}

} // namespace GameCore::Definition
