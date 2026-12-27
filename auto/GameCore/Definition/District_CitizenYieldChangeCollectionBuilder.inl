#pragma once
#include "GameCore/Definition/District_CitizenYieldChangeCollectionBuilder.hpp"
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
