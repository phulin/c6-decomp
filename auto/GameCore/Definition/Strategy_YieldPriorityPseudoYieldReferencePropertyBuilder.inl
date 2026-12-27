#pragma once
#include "GameCore/Definition/Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
namespace GameCore::Definition {
inline const char * Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join Strategy_YieldPriorities as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy_YieldPriority * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}
}
