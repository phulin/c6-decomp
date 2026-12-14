#include "GameCore/AI/CombatOrders.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21a7330
CombatOrders::CombatOrders() noexcept {
    CurrentPosition = MovePosition = AttackPosition = PlotCoord::Default();
    ExpectedDamage = MyDamage = MyDamageWithReturnStrike = 0;
    MoveIndex = -1;
    UnequalAttackIfStrikeback = DeathIfStrikeback = false;
    TargetIsReligious = TargetMustBeCaptured = TargetMustBePlundered = false;
}

// Linux XP2 RVA 0x21a73f0
CombatOrders::CombatOrders(GameCore::AI::CombatOrders &&) noexcept = default;

// Linux XP2 RVA 0x21a75e0
CombatOrders::CombatOrders(const GameCore::AI::CombatOrders &) = default;

// Linux XP2 RVA 0x21a7640
GameCore::AI::CombatOrders & CombatOrders::operator=(const GameCore::AI::CombatOrders &) = default;

} // namespace GameCore::AI
