#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Route_XP2RouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Route_XP2RouteReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320b00
    static const char * GetPropertySql();
    // XP2 declaration 0x2320b10
    static void AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Route * routeReference);
};

} // namespace GameCore::Definition
