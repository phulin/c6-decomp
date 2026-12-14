#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * building_YieldChangeBonusWithPower, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
