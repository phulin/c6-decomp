#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Terrain_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23232c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23232e0
    static void AssignProperty(GameCore::Definition::Terrain_YieldChange * terrain_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
