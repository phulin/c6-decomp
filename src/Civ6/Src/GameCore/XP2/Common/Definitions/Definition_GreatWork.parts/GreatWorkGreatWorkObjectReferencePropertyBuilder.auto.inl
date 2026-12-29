#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkGreatWorkObjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
namespace GameCore::Definition {
inline const char * GreatWorkGreatWorkObjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWorks as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatWorkGreatWorkObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * row, const GameCore::Definition::GreatWorkObjectType * value) {
    row->SetGreatWorkObjectReference(value);
}
}
