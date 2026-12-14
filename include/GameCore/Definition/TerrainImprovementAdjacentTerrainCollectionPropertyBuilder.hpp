#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TerrainImprovementAdjacentTerrainCollectionPropertyBuilder : public CollectionPropertyBuilder<TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, Improvement_ValidAdjacentTerrainReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
};

} // namespace GameCore::Definition
