#pragma once
#include "GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"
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
