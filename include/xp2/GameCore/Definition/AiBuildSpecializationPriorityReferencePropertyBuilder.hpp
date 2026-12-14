#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class AiBuildSpecializationPriorityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282e30
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e60
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * priorityReference);
};

} // namespace xp2::GameCore::Definition
