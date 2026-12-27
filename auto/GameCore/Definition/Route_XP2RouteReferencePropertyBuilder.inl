#pragma once
#include "GameCore/Definition/Route_XP2RouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
namespace GameCore::Definition {
inline const char * Route_XP2RouteReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Routes as T1 "
           "inner join Routes_XP2 as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Route_XP2RouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2 * row, const GameCore::Definition::Route * value) {
    row->SetRouteReference(value);
}
}
