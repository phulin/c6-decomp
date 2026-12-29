#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.h"
namespace GameCore::Definition {
inline const char * ExcludedDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedDistricts";
}
}
namespace GameCore::Definition {
inline const char * ExcludedDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, TraitType FROM ExcludedDistricts ORDER BY rowid";
}
}
