#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298b10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b40
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Feature * featureReference);
};

} // namespace xp2::GameCore::Definition
