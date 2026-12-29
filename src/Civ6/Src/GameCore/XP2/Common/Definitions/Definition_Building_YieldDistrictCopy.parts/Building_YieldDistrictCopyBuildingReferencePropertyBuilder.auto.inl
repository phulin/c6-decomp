#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopyBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
namespace GameCore::Definition {
inline const char * Building_YieldDistrictCopyBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_YieldDistrictCopies as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Building_YieldDistrictCopyBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}
}
