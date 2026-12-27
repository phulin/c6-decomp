#pragma once
#include "GameCore/Definition/Route_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Route_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Routes_XP2";
}
}
namespace GameCore::Definition {
inline const char * Route_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildOnlyWithUnit, BuildWithUnitChargeCost, PrereqTech, RouteType FROM Routes_XP2 "
           "ORDER BY rowid";
}
}
