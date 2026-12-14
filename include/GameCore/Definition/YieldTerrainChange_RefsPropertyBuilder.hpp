#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class YieldTerrainChange_RefsPropertyBuilder : public CollectionPropertyBuilder<YieldTerrainChange_RefsPropertyBuilder, Terrain_YieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
};

} // namespace GameCore::Definition
