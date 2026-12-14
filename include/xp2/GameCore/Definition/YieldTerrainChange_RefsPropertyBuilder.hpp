#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class YieldTerrainChange_RefsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>">> {
public:
    // XP2 declaration 0x23258a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325930
    static void AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Terrain_YieldChangeReferenceCollection && terrainChange_Refs);
};

} // namespace xp2::GameCore::Definition
