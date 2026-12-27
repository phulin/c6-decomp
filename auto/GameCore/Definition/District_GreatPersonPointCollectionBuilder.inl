#pragma once
#include "GameCore/Definition/District_GreatPersonPointCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * District_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_GreatPersonPoints";
}
}
namespace GameCore::Definition {
inline const char * District_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, GreatPersonClassType, PointsPerTurn FROM District_GreatPersonPoints "
           "ORDER BY rowid";
}
}
