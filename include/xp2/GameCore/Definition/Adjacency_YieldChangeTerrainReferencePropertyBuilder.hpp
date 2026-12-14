#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Adjacency_YieldChangeTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282150
    static const char * GetPropertySql();
    // XP2 declaration 0x22821b0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Terrain * terrainReference);
};

} // namespace xp2::GameCore::Definition
