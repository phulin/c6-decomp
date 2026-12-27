#pragma once
#include "GameCore/Definition/Strategy_YieldPriorityYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/Yield.hpp"
namespace GameCore::Definition {
inline const char * Strategy_YieldPriorityYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Strategy_YieldPriorities as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Strategy_YieldPriorityYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy_YieldPriority * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}
}
