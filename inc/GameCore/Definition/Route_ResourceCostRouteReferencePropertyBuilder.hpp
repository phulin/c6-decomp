#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Route; }
namespace GameCore::Definition { class Route_ResourceCost; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Route_ResourceCostRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23209e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a40
    static void AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Route * routeReference);
};

} // namespace GameCore::Definition
