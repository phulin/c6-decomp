#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093560
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

} // namespace GameCore::AI
