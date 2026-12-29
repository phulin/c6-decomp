#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class FeatureNotAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2293140
    static const char * GetPropertySql();
    // XP2 declaration 0x2293150
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
};

} // namespace GameCore::Definition
