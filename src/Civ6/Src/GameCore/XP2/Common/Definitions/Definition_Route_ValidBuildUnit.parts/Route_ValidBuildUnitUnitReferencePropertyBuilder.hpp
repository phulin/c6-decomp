#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Route_ValidBuildUnit; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Route_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ValidBuildUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320a90
    static const char * GetPropertySql();
    // XP2 declaration 0x2320aa0
    static void AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
