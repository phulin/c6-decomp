#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidFeaturePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298e20
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e30
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
