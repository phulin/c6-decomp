#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TerrainClassTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TerrainClassTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>">> {
public:
    // XP2 declaration 0x2323290
    static const char * GetPropertySql();
    // XP2 declaration 0x23232a0
    static void AssignProperty(GameCore::Definition::TerrainClass * terrainClass, GameCore::Definition::TerrainReferenceCollection && terrains);
};

} // namespace xp2::GameCore::Definition
