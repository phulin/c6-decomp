#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingValidTerrainsPropertyBuilder : public CollectionPropertyBuilder<BuildingValidTerrainsPropertyBuilder, TerrainReferenceCollection> {
public:
    // XP2 declaration 0x2286670
    static const char * GetPropertySql();
    // XP2 declaration 0x22866b0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

} // namespace GameCore::Definition
