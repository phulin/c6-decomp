#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Route_ValidBuildUnitRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320a60
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a70
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Route * routeReference);
};

} // namespace xp2::GameCore::Definition
