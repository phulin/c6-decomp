#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
namespace GameCore::Definition {
inline const char * GreatPersonClassDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join GreatPersonClasses as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatPersonClassDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}
}
