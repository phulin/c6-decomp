#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidTerrain; }
namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainReferenceCollection.hpp"

namespace GameCore::Definition {

class TerrainImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain> > {
public:
    // XP2 declaration 0x2322850
    static const char * GetPropertySql();
    // XP2 declaration 0x23228e0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
};

} // namespace GameCore::Definition
