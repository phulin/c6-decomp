#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class FeatureStartBiasFeatureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>">> {
public:
    // XP2 declaration 0x22931d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931e0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};

} // namespace xp2::GameCore::Definition
