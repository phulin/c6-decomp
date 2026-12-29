#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidAdjacentTerrain; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class TerrainImprovementAdjacentTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> > {
public:
    // XP2 declaration 0x2322820
    static const char * GetPropertySql();
    // XP2 declaration 0x2322830
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
};

} // namespace GameCore::Definition
