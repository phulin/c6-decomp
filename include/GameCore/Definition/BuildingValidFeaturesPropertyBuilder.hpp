#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingValidFeaturesPropertyBuilder : public CollectionPropertyBuilder<BuildingValidFeaturesPropertyBuilder, FeatureReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};

} // namespace GameCore::Definition
