#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Improvement_ValidFeature; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298dd0
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
