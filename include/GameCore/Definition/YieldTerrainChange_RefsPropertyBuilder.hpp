#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class YieldTerrainChange_RefsPropertyBuilder : public CollectionPropertyBuilder<YieldTerrainChange_RefsPropertyBuilder, Terrain_YieldChangeReferenceCollection> {
public:
    // XP2 declaration 0x23258a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325930
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
};

} // namespace GameCore::Definition
