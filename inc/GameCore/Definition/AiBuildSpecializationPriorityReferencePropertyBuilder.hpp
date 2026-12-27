#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AiBuildSpecialization; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AiBuildSpecializationPriorityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiBuildSpecializationPriorityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282e30
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e60
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * priorityReference);
};

} // namespace GameCore::Definition
