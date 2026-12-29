#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
namespace GameCore::Definition {
inline const char * Building_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_GreatPersonPoints";
}
}
namespace GameCore::Definition {
inline const char * Building_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, GreatPersonClassType, PointsPerTurn FROM Building_GreatPersonPoints "
           "ORDER BY rowid";
}
}
