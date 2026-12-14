#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Route_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320a90
    static const char * GetPropertySql();
    // XP2 declaration 0x2320aa0
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace xp2::GameCore::Definition
