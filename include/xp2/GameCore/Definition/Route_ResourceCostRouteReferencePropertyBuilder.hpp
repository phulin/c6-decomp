#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Route_ResourceCostRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23209e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a40
    static void AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Route * routeReference);
};

} // namespace xp2::GameCore::Definition
