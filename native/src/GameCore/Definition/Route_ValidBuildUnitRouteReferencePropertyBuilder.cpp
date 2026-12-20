#include "GameCore/Definition/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320a60
const char * Route_ValidBuildUnitRouteReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Routes as T1 "
           "inner join Route_ValidBuildUnits as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320a70
void Route_ValidBuildUnitRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * row, const GameCore::Definition::Route * value) {
    row->SetRouteReference(value);
}

} // namespace GameCore::Definition
