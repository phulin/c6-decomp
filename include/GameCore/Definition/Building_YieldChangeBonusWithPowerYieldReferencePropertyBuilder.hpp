#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2287c60
    static void AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * building_YieldChangeBonusWithPower, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
