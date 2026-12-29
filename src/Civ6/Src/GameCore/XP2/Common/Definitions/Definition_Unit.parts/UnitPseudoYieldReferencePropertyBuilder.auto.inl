#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
namespace GameCore::Definition {
inline const char * UnitPseudoYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PseudoYields as T1 "
           "inner join Units as T2 on T2.PseudoYieldType = T1.PseudoYieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitPseudoYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::PseudoYield * value) {
    row->SetPseudoYieldReference(value);
}
}
