#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureNotAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>">> {
public:
    // XP2 declaration 0x2293140
    static const char * GetPropertySql();
    // XP2 declaration 0x2293150
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
};

} // namespace GameCore::Definition
