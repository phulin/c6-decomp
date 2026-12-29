#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
namespace GameCore::Definition {
inline const char * Route_ValidBuildUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Route_ValidBuildUnits";
}
}
namespace GameCore::Definition {
inline const char * Route_ValidBuildUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RouteType, UnitType FROM Route_ValidBuildUnits ORDER BY rowid";
}
}
