#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class StartBiasFeature; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320fb0
    static void AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
