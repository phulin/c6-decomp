#pragma once

#include "GameCore/AI/CombatOrders.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21a7330
inline CombatOrders::CombatOrders()
    : ExpectedDamage(0), MyDamage(0), MoveIndex(-1), UnequalAttackIfStrikeback(false),
      DeathIfStrikeback(false), TargetMustBeCaptured(false), TargetMustBePlundered(false) {}

} // namespace GameCore::AI
