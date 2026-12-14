#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureNotNearFeaturesPropertyBuilder : public CollectionPropertyBuilder<FeatureNotNearFeaturesPropertyBuilder, FeatureReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
};

} // namespace GameCore::Definition
