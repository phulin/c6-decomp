#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093590
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

} // namespace GameCore::AI
