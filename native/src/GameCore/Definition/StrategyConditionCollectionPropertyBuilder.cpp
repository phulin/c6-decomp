#include <utility>
#include "GameCore/Definition/StrategyConditionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321330
const char * StrategyConditionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StrategyConditions as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23213c0
void StrategyConditionCollectionPropertyBuilder::AssignProperty(Strategy * strategy, StrategyConditionReferenceCollection && conditionCollection) {
    strategy->SetConditionCollection(std::move(conditionCollection));
}

} // namespace GameCore::Definition
