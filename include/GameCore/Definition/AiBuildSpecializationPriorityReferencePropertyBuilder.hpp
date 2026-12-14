#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AiBuildSpecializationPriorityReferencePropertyBuilder : public ScalerPropertyBuilder<AiBuildSpecializationPriorityReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * priorityReference);
};

} // namespace GameCore::Definition
