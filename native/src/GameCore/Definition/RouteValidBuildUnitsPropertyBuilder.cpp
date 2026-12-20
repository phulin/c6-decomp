#include <utility>
#include "GameCore/Definition/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Map/Route/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320620
const char * RouteValidBuildUnitsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Route_ValidBuildUnits as T1 "
           "inner join Routes as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23206b0
void RouteValidBuildUnitsPropertyBuilder::AssignProperty(Route * route, Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    route->SetValidBuildUnits(std::move(validBuildUnits));
}

} // namespace GameCore::Definition
