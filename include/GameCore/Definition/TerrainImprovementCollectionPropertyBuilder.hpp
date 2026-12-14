#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TerrainImprovementCollectionPropertyBuilder : public CollectionPropertyBuilder<TerrainImprovementCollectionPropertyBuilder, Improvement_ValidTerrainReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
};

} // namespace GameCore::Definition
