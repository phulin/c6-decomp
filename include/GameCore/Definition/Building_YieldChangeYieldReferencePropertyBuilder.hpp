#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287bd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287c00
    static void AssignProperty(GameCore::Definition::Building_YieldChange * building_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
