#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TerrainImprovementAdjacentTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>">> {
public:
    // XP2 declaration 0x2322820
    static const char * GetPropertySql();
    // XP2 declaration 0x2322830
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
};

} // namespace xp2::GameCore::Definition
