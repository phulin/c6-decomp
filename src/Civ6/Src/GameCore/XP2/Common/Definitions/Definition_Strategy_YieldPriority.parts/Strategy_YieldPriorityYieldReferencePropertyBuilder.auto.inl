#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.parts/Strategy_YieldPriorityYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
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
