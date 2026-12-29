#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.parts/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
namespace GameCore::Definition {
inline const char * Route_ValidBuildUnitRouteReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Routes as T1 "
           "inner join Route_ValidBuildUnits as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Route_ValidBuildUnitRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * row, const GameCore::Definition::Route * value) {
    row->SetRouteReference(value);
}
}
