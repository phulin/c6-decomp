#pragma once
#include "GameCore/Definition/Route_ResourceCostCollectionBuilder.hpp"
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
