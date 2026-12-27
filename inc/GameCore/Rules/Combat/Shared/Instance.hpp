#pragma once

#include "Libraries.hpp"

namespace GameCore::Combat { class Results; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/CombatTypes.hpp"
#include "GameCore/FixedPoint.hpp"

namespace GameCore::Rules::Combat::Shared {

class Instance {
public:
    // XP2 declaration 0x26ac700
    Instance() = default;
    // XP2 declaration 0x26ac710
    GameCore::FixedPoint GetNumberHolyCitiesCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x26ac8d0
    GameCore::FixedPoint GetNeighborCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
    // XP2 declaration 0x26acb90
    GameCore::FixedPoint GetNumberMilitaryPoliciesCombatBonus(const GameCore::Unit::Instance * pkUnit, GameCore::CombatTypes eCombatType, GameCore::Combat::Results * pkResults);
};

} // namespace GameCore::Rules::Combat::Shared
