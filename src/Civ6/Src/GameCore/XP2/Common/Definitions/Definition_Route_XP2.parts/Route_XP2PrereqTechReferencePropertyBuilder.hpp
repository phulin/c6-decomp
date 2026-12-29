#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Route_XP2; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Route_XP2PrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320ac0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320ae0
    static void AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
