#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingValidFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>">> {
public:
    // XP2 declaration 0x2286640
    static const char * GetPropertySql();
    // XP2 declaration 0x2286650
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};

} // namespace GameCore::Definition
