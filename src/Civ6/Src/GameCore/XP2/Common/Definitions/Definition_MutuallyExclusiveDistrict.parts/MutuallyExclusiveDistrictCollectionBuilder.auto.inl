#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"
namespace GameCore::Definition {
inline const char * MutuallyExclusiveDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MutuallyExclusiveDistricts";
}
}
namespace GameCore::Definition {
inline const char * MutuallyExclusiveDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, District, MutuallyExclusiveDistrict FROM MutuallyExclusiveDistricts ORDER BY rowid";
}
}
