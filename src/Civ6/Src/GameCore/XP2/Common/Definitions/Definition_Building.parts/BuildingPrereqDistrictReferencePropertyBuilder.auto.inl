#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrereqDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * BuildingPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Buildings as T2 on T2.PrereqDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::District * value) {
    row->SetPrereqDistrictReference(value);
}
}
