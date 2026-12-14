#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasFeatureFeatureReferencePropertyBuilder : public ScalerPropertyBuilder<StartBiasFeatureFeatureReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
