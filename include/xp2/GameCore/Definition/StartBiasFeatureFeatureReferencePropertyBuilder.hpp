#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartBiasFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320fb0
    static void AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Feature * featureReference);
};

} // namespace xp2::GameCore::Definition
