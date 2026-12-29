#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
namespace GameCore::Definition {
inline const char * Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join Project_GreatPersonPoints as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}
}
