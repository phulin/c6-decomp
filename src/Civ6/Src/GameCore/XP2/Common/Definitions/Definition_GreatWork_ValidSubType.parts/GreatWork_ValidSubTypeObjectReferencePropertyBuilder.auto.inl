#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.parts/GreatWork_ValidSubTypeObjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
namespace GameCore::Definition {
inline const char * GreatWork_ValidSubTypeObjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubTypeObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * row, const GameCore::Definition::GreatWorkObjectType * value) {
    row->SetObjectReference(value);
}
}
