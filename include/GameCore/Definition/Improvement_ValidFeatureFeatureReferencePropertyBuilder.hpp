#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidFeatureFeatureReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidFeatureFeatureReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
