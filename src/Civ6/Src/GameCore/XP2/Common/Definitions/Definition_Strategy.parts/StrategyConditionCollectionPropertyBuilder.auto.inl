#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyConditionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
namespace GameCore::Definition {
inline const char * StrategyConditionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StrategyConditions as T1 "
           "inner join Strategies as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void StrategyConditionCollectionPropertyBuilder::AssignProperty(Strategy * strategy, StrategyConditionReferenceCollection && conditionCollection) {
    strategy->SetConditionCollection(std::move(conditionCollection));
}
}
