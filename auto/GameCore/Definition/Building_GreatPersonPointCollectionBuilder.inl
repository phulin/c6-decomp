#pragma once
#include "GameCore/Definition/Building_GreatPersonPointCollectionBuilder.hpp"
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
