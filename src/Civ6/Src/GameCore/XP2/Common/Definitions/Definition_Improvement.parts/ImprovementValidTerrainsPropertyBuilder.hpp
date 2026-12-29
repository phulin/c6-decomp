#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class ImprovementValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2298600
    static const char * GetPropertySql();
    // XP2 declaration 0x2298610
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

} // namespace GameCore::Definition
