#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093530
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

} // namespace GameCore::AI
