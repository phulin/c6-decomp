#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Route; }
namespace GameCore::Definition { class Route_ValidBuildUnit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Route_ValidBuildUnitRouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitRouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320a60
    static const char * GetPropertySql();
    // XP2 declaration 0x2320a70
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Route * routeReference);
};

} // namespace GameCore::Definition
