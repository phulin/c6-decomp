#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Feature_RemoveFeatureReferencePropertyBuilder : public ScalerPropertyBuilder<Feature_RemoveFeatureReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Feature * featureReference);
};

} // namespace GameCore::Definition
