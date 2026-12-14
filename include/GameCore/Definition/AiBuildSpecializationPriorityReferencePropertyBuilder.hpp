#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AiBuildSpecializationPriorityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282e30
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e60
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * priorityReference);
};

} // namespace GameCore::Definition
