#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeNameTribeTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
namespace GameCore::Definition {
inline const char * BarbarianTribeNameTribeTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribes as T1 "
           "inner join BarbarianTribeNames as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BarbarianTribeNameTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName * row, const GameCore::Definition::BarbarianTribe * value) {
    row->SetTribeTypeReference(value);
}
}
