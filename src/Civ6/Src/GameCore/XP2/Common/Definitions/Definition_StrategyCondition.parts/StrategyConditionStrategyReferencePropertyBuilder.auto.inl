#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.parts/StrategyConditionStrategyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
namespace GameCore::Definition {
inline const char * StrategyConditionStrategyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Strategies as T1 "
           "inner join StrategyConditions as T2 on T2.StrategyType = T1.StrategyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StrategyConditionStrategyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StrategyCondition * row, const GameCore::Definition::Strategy * value) {
    row->SetStrategyReference(value);
}
}
