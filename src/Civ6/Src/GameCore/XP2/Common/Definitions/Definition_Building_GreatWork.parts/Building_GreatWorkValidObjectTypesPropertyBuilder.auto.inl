#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWorkValidObjectTypesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
namespace GameCore::Definition {
inline const char * Building_GreatWorkValidObjectTypesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "inner join GreatWorkSlotTypes as T3 on T3.GreatWorkSlotType = T2.GreatWorkSlotType "
           "inner join Building_GreatWorks as T4 on T4.GreatWorkSlotType = T3.GreatWorkSlotType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void Building_GreatWorkValidObjectTypesPropertyBuilder::AssignProperty(Building_GreatWork * building_GreatWork, GreatWorkObjectTypeReferenceCollection && validObjectTypes) {
    building_GreatWork->SetValidObjectTypes(std::move(validObjectTypes));
}
}
