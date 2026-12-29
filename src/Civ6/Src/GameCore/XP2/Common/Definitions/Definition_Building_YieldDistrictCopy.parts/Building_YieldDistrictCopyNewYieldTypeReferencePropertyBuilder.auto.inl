#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_YieldDistrictCopies as T2 on T2.NewYieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * row, const GameCore::Definition::Yield * value) {
    row->SetNewYieldTypeReference(value);
}
}
