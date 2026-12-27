#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Route_ValidBuildUnit; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Route_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320a90
    static const char * GetPropertySql();
    // XP2 declaration 0x2320aa0
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
