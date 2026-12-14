#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TerrainValidResourcesPropertyBuilder : public CollectionPropertyBuilder<TerrainValidResourcesPropertyBuilder, ResourceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Terrain * terrain, GameCore::Definition::ResourceReferenceCollection && validResources);
};

} // namespace GameCore::Definition
