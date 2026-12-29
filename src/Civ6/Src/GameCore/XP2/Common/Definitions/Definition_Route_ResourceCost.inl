#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.h"
namespace GameCore::Definition {
inline const char * Route_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Route_ResourceCosts";
}
}
namespace GameCore::Definition {
inline const char * Route_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildWithUnitCost, ResourceType, RouteType FROM Route_ResourceCosts ORDER BY rowid";
}
}
