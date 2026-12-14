#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class AiBuildSpecializationYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::AiBuildSpecializationYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e90
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
