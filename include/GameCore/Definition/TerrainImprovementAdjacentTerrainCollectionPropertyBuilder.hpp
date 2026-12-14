#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TerrainImprovementAdjacentTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>">> {
public:
    // XP2 declaration 0x2322820
    static const char * GetPropertySql();
    // XP2 declaration 0x2322830
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
};

} // namespace GameCore::Definition
