#pragma once
#include "GameCore/Definition/RouteCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RouteCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Routes";
}
}
namespace GameCore::Definition {
inline const char * RouteCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, MovementCost, Name, PlacementRequiresOwnedTile, "
           "PlacementRequiresRoutePresent, PlacementValue, PrereqEra, RouteType, SupportsBridges FROM Routes "
           "ORDER BY rowid";
}
}
