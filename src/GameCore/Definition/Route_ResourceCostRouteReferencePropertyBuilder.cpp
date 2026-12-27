#include "GameCore/Definition/Route_ResourceCostRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "GameCore/Map/Route/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23209e0
const char * Route_ResourceCostRouteReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Routes as T1 "
           "inner join Route_ResourceCosts as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320a40
void Route_ResourceCostRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * row, const GameCore::Definition::Route * value) {
    row->SetRouteReference(value);
}

} // namespace GameCore::Definition
