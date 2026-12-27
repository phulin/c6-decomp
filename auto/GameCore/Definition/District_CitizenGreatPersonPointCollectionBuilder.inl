#pragma once
#include "GameCore/Definition/District_CitizenGreatPersonPointCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * District_CitizenGreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_CitizenGreatPersonPoints";
}
}
namespace GameCore::Definition {
inline const char * District_CitizenGreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, GreatPersonClassType, PointsPerTurn FROM "
           "District_CitizenGreatPersonPoints ORDER BY rowid";
}
}
