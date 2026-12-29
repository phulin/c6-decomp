#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
namespace GameCore::Definition {
inline const char * RouteValidBuildUnitsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Route_ValidBuildUnits as T1 "
           "inner join Routes as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void RouteValidBuildUnitsPropertyBuilder::AssignProperty(Route * route, Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    route->SetValidBuildUnits(std::move(validBuildUnits));
}
}
