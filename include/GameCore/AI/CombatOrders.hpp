#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace GameCore::AI {

class CombatOrders {
public:
    // XP2 declaration 0x21a7330
    CombatOrders();
    // XP2 declaration 0x21a73f0
    CombatOrders(GameCore::AI::CombatOrders &&);
    // XP2 declaration 0x21a75e0
    CombatOrders(const GameCore::AI::CombatOrders &);
    // XP2 declaration 0x21a7640
    GameCore::AI::CombatOrders & operator=(const GameCore::AI::CombatOrders &);
private:
    GameCore::Player::UnitID SourceUnit;  // 0x0
    GameCore::PlotCoord CurrentPosition;  // 0x8
    GameCore::PlotCoord MovePosition;  // 0x10
    GameCore::PlotCoord AttackPosition;  // 0x18
    int ExpectedDamage;  // 0x20
    int MyDamage;  // 0x24
    int MyDamageWithReturnStrike;  // 0x28
    int MoveIndex;  // 0x2c
    bool UnequalAttackIfStrikeback;  // 0x30
    bool DeathIfStrikeback;  // 0x31
    bool TargetIsReligious;  // 0x32
    bool TargetMustBeCaptured;  // 0x33
    bool TargetMustBePlundered;  // 0x34
};

} // namespace GameCore::AI
