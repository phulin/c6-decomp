#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Route_XP2PrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320ac0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320ae0
    static void AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
