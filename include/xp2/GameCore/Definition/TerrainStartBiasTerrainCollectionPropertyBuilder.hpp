#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TerrainStartBiasTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>">> {
public:
    // XP2 declaration 0x2322bc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322bd0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
};

} // namespace xp2::GameCore::Definition
