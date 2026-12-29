#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class StartBiasTerrain; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class TerrainStartBiasTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> > {
public:
    // XP2 declaration 0x2322bc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322bd0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
};

} // namespace GameCore::Definition
