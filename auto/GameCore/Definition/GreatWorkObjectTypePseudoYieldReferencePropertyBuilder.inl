#pragma once
#include "GameCore/Definition/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
namespace GameCore::Definition {
inline const char * GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join GreatWorkObjectTypes as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWorkObjectType * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}
}
