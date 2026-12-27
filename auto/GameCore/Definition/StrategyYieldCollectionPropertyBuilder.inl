#pragma once
#include "GameCore/Definition/StrategyYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
namespace GameCore::Definition {
inline const char * StrategyYieldCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategy_YieldPriorities as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void StrategyYieldCollectionPropertyBuilder::AssignProperty(Strategy * strategy, Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    strategy->SetYieldCollection(std::move(yieldCollection));
}
}
