#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>">> {
public:
    // XP2 declaration 0x228f960
    static const char * GetPropertySql();
    // XP2 declaration 0x228f970
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

} // namespace xp2::GameCore::Definition
