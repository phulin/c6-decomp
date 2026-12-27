#pragma once
#include "GameCore/Definition/StrategyPriorityCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
namespace GameCore::Definition {
inline const char * StrategyPriorityCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategy_Priorities as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void StrategyPriorityCollectionPropertyBuilder::AssignProperty(Strategy * strategy, Strategy_PriorityReferenceCollection && priorityCollection) {
    strategy->SetPriorityCollection(std::move(priorityCollection));
}
}
