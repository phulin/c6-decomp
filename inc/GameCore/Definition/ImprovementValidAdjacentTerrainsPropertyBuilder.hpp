#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_ValidAdjacentTerrain; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainReferenceCollection.hpp"

namespace GameCore::Definition {

class ImprovementValidAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> > {
public:
    // XP2 declaration 0x2297b50
    static const char * GetPropertySql();
    // XP2 declaration 0x2297be0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains);
};

} // namespace GameCore::Definition
