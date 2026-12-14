#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementValidFeaturesPropertyBuilder : public CollectionPropertyBuilder<ImprovementValidFeaturesPropertyBuilder, FeatureReferenceCollection> {
public:
    // XP2 declaration 0x2298250
    static const char * GetPropertySql();
    // XP2 declaration 0x2298260
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};

} // namespace GameCore::Definition
