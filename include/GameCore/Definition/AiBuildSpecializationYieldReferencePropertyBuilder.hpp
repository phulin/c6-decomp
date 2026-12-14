#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AiBuildSpecializationYieldReferencePropertyBuilder : public ScalerPropertyBuilder<AiBuildSpecializationYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
