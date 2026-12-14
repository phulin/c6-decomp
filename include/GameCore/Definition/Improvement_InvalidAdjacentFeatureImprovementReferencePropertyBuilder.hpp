#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b70
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
