#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangeTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282150
    static const char * GetPropertySql();
    // XP2 declaration 0x22821b0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Terrain * terrainReference);
};

} // namespace GameCore::Definition
