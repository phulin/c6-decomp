#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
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
