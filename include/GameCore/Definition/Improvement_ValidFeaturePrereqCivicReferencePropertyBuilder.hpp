#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e00
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
