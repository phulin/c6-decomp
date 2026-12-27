#pragma once
#include "GameCore/Definition/Adjacent_AppealYieldChangeCollectionBuilder.hpp"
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
