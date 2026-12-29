#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Route; }
namespace GameCore::Definition { class Route_XP2; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Route_XP2RouteReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2RouteReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320b00
    static const char * GetPropertySql();
    // XP2 declaration 0x2320b10
    static void AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Route * routeReference);
};

} // namespace GameCore::Definition
