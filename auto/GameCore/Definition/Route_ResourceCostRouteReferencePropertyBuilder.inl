#pragma once
#include "GameCore/Definition/Route_ResourceCostRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
namespace GameCore::Definition {
inline const char * Route_ResourceCostRouteReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Routes as T1 "
           "inner join Route_ResourceCosts as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Route_ResourceCostRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * row, const GameCore::Definition::Route * value) {
    row->SetRouteReference(value);
}
}
