#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitCommandPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324e10
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e20
    static void AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
