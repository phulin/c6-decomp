#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Combat { class Results; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::Rules::Combat::Shared {

class Instance {
public:
    // XP2 declaration 0x26ac700
    Instance();
    // XP2 declaration 0x26ac710
    GameCore::FixedPoint GetNumberHolyCitiesCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x26ac8d0
    GameCore::FixedPoint GetNeighborCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x26acb90
    GameCore::FixedPoint GetNumberMilitaryPoliciesCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
};

} // namespace GameCore::Rules::Combat::Shared
