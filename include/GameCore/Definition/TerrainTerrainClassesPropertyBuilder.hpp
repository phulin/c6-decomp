#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TerrainTerrainClassesPropertyBuilder : public CollectionPropertyBuilder<TerrainTerrainClassesPropertyBuilder, TerrainClassReferenceCollection> {
public:
    // XP2 declaration 0x2322bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322c80
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
};

} // namespace GameCore::Definition
