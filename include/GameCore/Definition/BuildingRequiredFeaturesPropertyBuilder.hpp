#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingRequiredFeaturesPropertyBuilder : public CollectionPropertyBuilder<BuildingRequiredFeaturesPropertyBuilder, FeatureReferenceCollection> {
public:
    // XP2 declaration 0x2285c50
    static const char * GetPropertySql();
    // XP2 declaration 0x2285c90
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
};

} // namespace GameCore::Definition
