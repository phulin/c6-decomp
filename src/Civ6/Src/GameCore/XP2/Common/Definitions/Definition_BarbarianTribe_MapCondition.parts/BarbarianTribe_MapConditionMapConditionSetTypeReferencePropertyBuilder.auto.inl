#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.parts/BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
namespace GameCore::Definition {
inline const char * BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribe_MapConditionSets as T1 "
           "inner join BarbarianTribe_MapConditions as T2 on T2.MapConditionSetType = T1.MapConditionSetType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe_MapCondition * row, const GameCore::Definition::BarbarianTribe_MapConditionSet * value) {
    row->SetMapConditionSetTypeReference(value);
}
}
