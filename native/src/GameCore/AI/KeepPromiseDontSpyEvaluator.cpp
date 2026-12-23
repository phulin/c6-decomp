#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontSpyEvaluator.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093500
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

} // namespace GameCore::AI
