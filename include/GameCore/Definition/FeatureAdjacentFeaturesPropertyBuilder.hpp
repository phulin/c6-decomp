#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureAdjacentFeaturesPropertyBuilder : public CollectionPropertyBuilder<FeatureAdjacentFeaturesPropertyBuilder, FeatureReferenceCollection> {
public:
    // XP2 declaration 0x22929e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22929f0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
};

} // namespace GameCore::Definition
