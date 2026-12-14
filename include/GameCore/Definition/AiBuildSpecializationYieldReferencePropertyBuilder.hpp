#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AiBuildSpecializationYieldReferencePropertyBuilder : public ScalerPropertyBuilder<AiBuildSpecializationYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e90
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
