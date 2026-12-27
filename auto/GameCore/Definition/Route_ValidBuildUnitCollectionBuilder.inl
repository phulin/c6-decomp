#pragma once
#include "GameCore/Definition/Route_ValidBuildUnitCollectionBuilder.hpp"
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
