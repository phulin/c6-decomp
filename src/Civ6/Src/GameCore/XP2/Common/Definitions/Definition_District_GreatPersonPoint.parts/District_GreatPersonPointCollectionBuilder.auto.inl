#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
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
