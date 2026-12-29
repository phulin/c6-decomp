#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.parts/BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribes as T1 "
           "inner join BarbarianTribe_MapConditionSets as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe_MapConditionSet * row, const GameCore::Definition::BarbarianTribe * value) {
    row->SetTribeTypeReference(value);
}
}
