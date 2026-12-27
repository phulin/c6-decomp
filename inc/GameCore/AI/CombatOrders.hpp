#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI {

struct CombatOrders {
    GameCore::Player::UnitID SourceUnit;
    GameCore::PlotCoord CurrentPosition;
    GameCore::PlotCoord MovePosition;
    GameCore::PlotCoord AttackPosition;
    int ExpectedDamage;
    int MyDamage;
    int MyDamageWithReturnStrike;
    int MoveIndex;
    bool UnequalAttackIfStrikeback;
    bool DeathIfStrikeback;
    bool TargetIsReligious;
    bool TargetMustBeCaptured;
    bool TargetMustBePlundered;
    // XP2 declaration 0x21a7330
    CombatOrders();
};

} // namespace GameCore::AI
