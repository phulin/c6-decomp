#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TerrainTerrainClassesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TerrainTerrainClassesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>">> {
public:
    // XP2 declaration 0x2322bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322c80
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
};

} // namespace GameCore::Definition
