#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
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
