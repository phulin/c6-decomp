#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.parts/District_CitizenYieldChangeDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.h"
namespace GameCore::Definition {
inline const char * District_CitizenYieldChangeDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join District_CitizenYieldChanges as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void District_CitizenYieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenYieldChange * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}
}
