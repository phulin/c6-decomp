#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.parts/GreatWork_ValidSubTypeSlotReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
namespace GameCore::Definition {
inline const char * GreatWork_ValidSubTypeSlotReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkSlotTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkSlotType = T1.GreatWorkSlotType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubTypeSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * row, const GameCore::Definition::GreatWorkSlotType * value) {
    row->SetSlotReference(value);
}
}
