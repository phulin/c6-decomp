#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TerrainImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TerrainImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>">> {
public:
    // XP2 declaration 0x2322850
    static const char * GetPropertySql();
    // XP2 declaration 0x23228e0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
};

} // namespace GameCore::Definition
