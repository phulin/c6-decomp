#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building_YieldChangeBonusWithPower; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2287c60
    static void AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * building_YieldChangeBonusWithPower, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
