#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasFeatureCivilizationReferencePropertyBuilder : public ScalerPropertyBuilder<StartBiasFeatureCivilizationReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace GameCore::Definition
