#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementValidFeaturesPropertyBuilder : public CollectionPropertyBuilder<ImprovementValidFeaturesPropertyBuilder, FeatureReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};

} // namespace GameCore::Definition
