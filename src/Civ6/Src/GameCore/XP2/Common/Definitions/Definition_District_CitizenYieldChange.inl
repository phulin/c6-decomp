#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.h"
namespace GameCore::Definition {
inline const char * District_CitizenYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_CitizenYieldChanges";
}
}
namespace GameCore::Definition {
inline const char * District_CitizenYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChange, YieldType FROM District_CitizenYieldChanges ORDER BY rowid";
}
}
