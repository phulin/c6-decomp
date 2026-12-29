#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * BoostDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Boosts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}
}
