#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class DistrictValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x228f960
    static const char * GetPropertySql();
    // XP2 declaration 0x228f970
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

} // namespace GameCore::Definition
