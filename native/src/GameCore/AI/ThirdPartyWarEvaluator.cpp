#include "FixedPointT.inl"
#include "GameCore/AI/ThirdPartyWarEvaluator.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20892a0
GameCore::FixedPoint ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

} // namespace GameCore::AI
