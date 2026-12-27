#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Feature; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/FeatureReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingValidFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2286640
    static const char * GetPropertySql();
    // XP2 declaration 0x2286650
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};

} // namespace GameCore::Definition
