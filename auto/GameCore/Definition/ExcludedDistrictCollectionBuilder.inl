#pragma once
#include "GameCore/Definition/ExcludedDistrictCollectionBuilder.hpp"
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
