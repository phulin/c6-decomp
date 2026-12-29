#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
namespace GameCore::Definition {
inline const char * Building_YieldDistrictCopyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldDistrictCopies";
}
}
namespace GameCore::Definition {
inline const char * Building_YieldDistrictCopyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, NewYieldType, OldYieldType FROM Building_YieldDistrictCopies ORDER BY "
           "rowid";
}
}
