#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureAdjacentTerrainsPropertyBuilder : public CollectionPropertyBuilder<FeatureAdjacentTerrainsPropertyBuilder, TerrainReferenceCollection> {
public:
    // XP2 declaration 0x2292a10
    static const char * GetPropertySql();
    // XP2 declaration 0x2292a20
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && adjacentTerrains);
};

} // namespace GameCore::Definition
