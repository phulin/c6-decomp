#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivilizationStartBiasFeatureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>">> {
public:
    // XP2 declaration 0x228a180
    static const char * GetPropertySql();
    // XP2 declaration 0x228a210
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};

} // namespace xp2::GameCore::Definition
