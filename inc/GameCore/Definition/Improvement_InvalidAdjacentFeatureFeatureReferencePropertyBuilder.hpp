#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Improvement_InvalidAdjacentFeature; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b40
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
