#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298b60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b70
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
