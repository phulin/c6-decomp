#pragma once
#include "GameCore/Definition/CongressAiChangePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
namespace GameCore::Definition {
inline const char * CongressAiChangePseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join CongressAiChanges as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void CongressAiChangePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}
}
