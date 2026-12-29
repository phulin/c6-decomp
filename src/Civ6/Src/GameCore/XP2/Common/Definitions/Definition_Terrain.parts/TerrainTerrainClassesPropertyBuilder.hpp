#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Terrain; }
namespace GameCore::Definition { class TerrainClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class TerrainTerrainClassesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainTerrainClassesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> > {
public:
    // XP2 declaration 0x2322bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322c80
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
};

} // namespace GameCore::Definition
