#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TerrainTerrainClassesPropertyBuilder : public CollectionPropertyBuilder<TerrainTerrainClassesPropertyBuilder, TerrainClassReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
};

} // namespace GameCore::Definition
