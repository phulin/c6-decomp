#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Terrain; }
namespace GameCore::Definition { class TerrainClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class TerrainClassTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainClassTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2323290
    static const char * GetPropertySql();
    // XP2 declaration 0x23232a0
    static void AssignProperty(GameCore::Definition::TerrainClass * terrainClass, GameCore::Definition::TerrainReferenceCollection && terrains);
};

} // namespace GameCore::Definition
