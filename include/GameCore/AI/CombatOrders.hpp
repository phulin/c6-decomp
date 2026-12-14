#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace GameCore::AI {

class CombatOrders {
public:
    CombatOrders() noexcept;
    CombatOrders(GameCore::AI::CombatOrders &&) noexcept;
    CombatOrders(const GameCore::AI::CombatOrders &);
    GameCore::AI::CombatOrders & operator=(const GameCore::AI::CombatOrders &);
private:
    friend class Tactical;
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
