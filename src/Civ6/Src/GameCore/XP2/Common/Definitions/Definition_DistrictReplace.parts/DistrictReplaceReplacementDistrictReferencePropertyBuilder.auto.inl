#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceReplacementDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
namespace GameCore::Definition {
inline const char * DistrictReplaceReplacementDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join DistrictReplaces as T2 on T2.CivUniqueDistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DistrictReplaceReplacementDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace * row, const GameCore::Definition::District * value) {
    row->SetReplacementDistrictReference(value);
}
}
