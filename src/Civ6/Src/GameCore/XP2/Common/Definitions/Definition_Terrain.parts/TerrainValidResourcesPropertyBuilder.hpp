#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class TerrainValidResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource> > {
public:
    // XP2 declaration 0x2322f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2322fb0
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::ResourceReferenceCollection && validResources);
};

} // namespace GameCore::Definition
