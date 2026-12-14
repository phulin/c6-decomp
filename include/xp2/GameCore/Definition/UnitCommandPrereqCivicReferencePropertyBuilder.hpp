#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitCommandPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324de0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324df0
    static void AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace xp2::GameCore::Definition
