#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.parts/District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
namespace GameCore::Definition {
inline const char * District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join District_CitizenGreatPersonPoints as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}
}
