#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
namespace GameCore::Definition {
inline const char * Adjacent_AppealYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Adjacent_AppealYieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Adjacent_AppealYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, Description, DistrictType, MaximumValue, MinimumValue, Unimproved, "
           "YieldChange, YieldType FROM Adjacent_AppealYieldChanges ORDER BY rowid";
}
}
