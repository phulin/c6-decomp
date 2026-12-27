#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/FeatureReferenceCollection.hpp"

namespace GameCore::Definition {

class FeatureNotNearFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotNearFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2293170
    static const char * GetPropertySql();
    // XP2 declaration 0x2293180
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
};

} // namespace GameCore::Definition
