#include "FixedPointT.inl"
#include "GameCore/AI/ThirdPartyWarEvaluator.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20892a0
GameCore::FixedPoint ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

// Linux XP2 RVA 0x20893e0
bool ThirdPartyWarEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x2092300
void ThirdPartyWarEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x20893f0
void ThirdPartyWarEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

} // namespace GameCore::AI
