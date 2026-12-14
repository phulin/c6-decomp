#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Route_ValidBuildUnitRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320a60
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a70
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Route * routeReference);
};

} // namespace GameCore::Definition
