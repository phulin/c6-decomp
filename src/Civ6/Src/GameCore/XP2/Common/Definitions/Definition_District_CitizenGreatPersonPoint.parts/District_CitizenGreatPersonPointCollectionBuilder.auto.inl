#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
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
